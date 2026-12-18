/* wayland window management code shared by wayland and opengl drivers */

#include <sys/types.h>
#include <poll.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
/* BTN_* from linux/input.h (avoid header conflict with fb KEY_* macros) */
#define BTN_LEFT 0x110
#define BTN_RIGHT 0x111
#define BTN_MIDDLE 0x112

#ifndef DISABLE_WAYLAND

#include "../fb_gfx.h"
#include "fb_gfx_wayland.h"
#include "../../rtlib/unix/fb_private_scancodes_wayland.h"
#include <pthread.h>
#include <time.h>
#include <stdio.h>

WAYLANDDRIVER fb_wayland;
static int wayland_ready = 0;

static int has_focus = FALSE, cursor_shown = TRUE, mouse_on = FALSE;
static int mouse_x = 0, mouse_y = 0, mouse_z = 0, mouse_w = 0, mouse_buttons = 0;
static int close_requested = FALSE;
static int configured = FALSE;
static int cur_w = 0, cur_h = 0, cur_refresh = 0;
static int *modes_list = NULL, modes_count = 0, modes_cap = 0;
static uint32_t cursor_serial, last_click_time;
static int last_click_button;
static int fullscreen_requested;

static void add_mode(int w, int h) {
    int i;
    for (i = 0; i < modes_count; i += 2) {
        if (modes_list[i] == w && modes_list[i+1] == h) return;
    }
    if (modes_count + 2 > modes_cap) {
        int new_cap = modes_cap ? modes_cap * 2 : 64;
        int *tmp = realloc(modes_list, new_cap * sizeof(int));
        if (!tmp) return;
        modes_list = tmp; modes_cap = new_cap;
    }
    modes_list[modes_count++] = w;
    modes_list[modes_count++] = h;
}

static void output_geometry(void *data, struct wl_output *output, int32_t x, int32_t y,
    int32_t physical_width, int32_t physical_height, int32_t subpixel,
    const char *make, const char *model, int32_t transform) { (void)data;(void)output;(void)x;(void)y;(void)physical_width;(void)physical_height;(void)subpixel;(void)make;(void)model;(void)transform; }

static void output_mode_cb(void *data, struct wl_output *output, uint32_t flags, int32_t width, int32_t height, int32_t refresh) {
    (void)data;(void)output;
    add_mode(width, height);
    if (flags & WL_OUTPUT_MODE_CURRENT) {
        cur_w = width; cur_h = height; cur_refresh = refresh / 1000;
        if (data && fb_wayland.refresh_rate <= 0) fb_wayland.refresh_rate = cur_refresh;
        if (data && __fb_gfx) __fb_gfx->refresh_rate = fb_wayland.refresh_rate;
    }
}

static void output_done(void *data, struct wl_output *output) { (void)data;(void)output; }
static void output_scale(void *data, struct wl_output *output, int32_t factor) { (void)data;(void)output;(void)factor; }
static void output_name(void *data, struct wl_output *output, const char *name) { (void)data;(void)output;(void)name; }
static void output_description(void *data, struct wl_output *output, const char *description) { (void)data;(void)output;(void)description; }

static const struct wl_output_listener output_listener = {
    .geometry = output_geometry,
    .mode = output_mode_cb,
    .done = output_done,
    .scale = output_scale,
    .name = output_name,
    .description = output_description,
};

static void seat_capabilities(void *data, struct wl_seat *seat, uint32_t caps);
static void seat_name(void *data, struct wl_seat *seat, const char *name);
static const struct wl_seat_listener seat_listener = {
    .capabilities = seat_capabilities,
    .name = seat_name,
};

static void registry_global(void *data, struct wl_registry *registry, uint32_t name, const char *interface, uint32_t version) {
    (void)data;
    if (strcmp(interface, wl_compositor_interface.name) == 0) {
        fb_wayland.compositor = wl_registry_bind(registry, name, &wl_compositor_interface, 1);
    } else if (strcmp(interface, wl_shm_interface.name) == 0) {
        fb_wayland.shm = wl_registry_bind(registry, name, &wl_shm_interface, 1);
    } else if (strcmp(interface, wl_seat_interface.name) == 0) {
        fb_wayland.seat = wl_registry_bind(registry, name, &wl_seat_interface, 1);
        wl_seat_add_listener(fb_wayland.seat, &seat_listener, NULL);
    } else if (strcmp(interface, xdg_wm_base_interface.name) == 0) {
        fb_wayland.wm_base = wl_registry_bind(registry, name, &xdg_wm_base_interface, 1);
    } else if (strcmp(interface, zxdg_decoration_manager_v1_interface.name) == 0) {
        fb_wayland.decoration_manager = wl_registry_bind(registry, name, &zxdg_decoration_manager_v1_interface, 1);
    } else if (strcmp(interface, wl_output_interface.name) == 0) {
        struct wl_output *o = wl_registry_bind(registry, name, &wl_output_interface, 1);
        if (fb_wayland.num_outputs >= fb_wayland.cap_outputs) {
            int new_cap = fb_wayland.cap_outputs ? fb_wayland.cap_outputs * 2 : 4;
            struct wl_output **tmp = realloc(fb_wayland.outputs, new_cap * sizeof(struct wl_output*));
            if (!tmp) { wl_output_destroy(o); return; }
            fb_wayland.outputs = tmp; fb_wayland.cap_outputs = new_cap;
        }
        fb_wayland.outputs[fb_wayland.num_outputs++] = o;
        wl_output_add_listener(o, &output_listener, o);
    }
}

static void registry_global_remove(void *data, struct wl_registry *registry, uint32_t name) {
    (void)data;(void)registry;(void)name;
}

static const struct wl_registry_listener registry_listener = {
    .global = registry_global,
    .global_remove = registry_global_remove,
};

/* xdg surface */
static void xdg_surface_configure_cb(void *data, struct xdg_surface *xdg_surface, uint32_t serial) {
    (void)data;
    xdg_surface_ack_configure(xdg_surface, serial);
    configured = TRUE;
}

static const struct xdg_surface_listener xdg_surface_listener = {
    .configure = xdg_surface_configure_cb,
};

/* toplevel */
static void toplevel_configure_cb(void *data, struct xdg_toplevel *toplevel, int32_t width, int32_t height, struct wl_array *states) {
    (void)data; (void)toplevel; (void)width; (void)height;
    /* The compositor may choose a larger fullscreen extent. Keep the BASIC
     * framebuffer size; xdg-shell specifies centering and border fill. */
    fb_wayland.flags &= ~DRIVER_FULLSCREEN;
    uint32_t *state;
    wl_array_for_each(state, states) {
        if (*state == XDG_TOPLEVEL_STATE_FULLSCREEN)
            fb_wayland.flags |= DRIVER_FULLSCREEN;
    }
    fullscreen_requested = (fb_wayland.flags & DRIVER_FULLSCREEN) != 0;
}

static void toplevel_close_cb(void *data, struct xdg_toplevel *toplevel) {
    (void)data;(void)toplevel;
    close_requested = TRUE;
}

static const struct xdg_toplevel_listener toplevel_listener = {
    .configure = toplevel_configure_cb,
    .close = toplevel_close_cb,
};

/* xdg wm base ping */
static void wm_base_ping(void *data, struct xdg_wm_base *wm_base, uint32_t serial) {
    (void)data;
    xdg_wm_base_pong(wm_base, serial);
}
static const struct xdg_wm_base_listener wm_base_listener = {
    .ping = wm_base_ping,
};

/* pointer */
/* Callback signature is dictated by struct wl_pointer_listener. */
// cppcheck-suppress constParameterCallback
static void pointer_enter(void *data, struct wl_pointer *pointer, uint32_t serial, struct wl_surface *surface, wl_fixed_t sx, wl_fixed_t sy) {
    (void)data;
    if (surface != fb_wayland.surface) return;
    cursor_serial = serial;
    mouse_x = wl_fixed_to_int(sx);
    mouse_y = wl_fixed_to_int(sy);
    mouse_on = TRUE;
    EVENT e = { .type = EVENT_MOUSE_ENTER };
    fb_hPostEvent(&e);
    if (cursor_shown && fb_wayland.cursor_left_ptr) {
        struct wl_cursor_image *image = fb_wayland.cursor_left_ptr->images[0];
        struct wl_buffer *buf = wl_cursor_image_get_buffer(image);
        wl_pointer_set_cursor(pointer, serial, fb_wayland.cursor_surface, image->hotspot_x, image->hotspot_y);
        wl_surface_attach(fb_wayland.cursor_surface, buf, 0, 0);
        wl_surface_damage(fb_wayland.cursor_surface, 0, 0, image->width, image->height);
        wl_surface_commit(fb_wayland.cursor_surface);
    } else {
        wl_pointer_set_cursor(pointer, serial, NULL, 0, 0);
    }
}
static void pointer_leave(void *data, struct wl_pointer *pointer, uint32_t serial, struct wl_surface *surface) {
    (void)data;(void)pointer;(void)serial;(void)surface;
    if (!mouse_on) return;
    mouse_on = FALSE;
    mouse_buttons = 0;
    cursor_serial = 0;
    last_click_button = 0;
    EVENT e = { .type = EVENT_MOUSE_EXIT };
    fb_hPostEvent(&e);
}
static void pointer_motion(void *data, struct wl_pointer *pointer, uint32_t time, wl_fixed_t sx, wl_fixed_t sy) {
    (void)data;(void)pointer;(void)time;
    if (!mouse_on) return;
    int old_x = mouse_x, old_y = mouse_y;
    mouse_x = wl_fixed_to_int(sx);
    mouse_y = wl_fixed_to_int(sy);
    int scale = __fb_gfx->scanline_size;
    EVENT e = { .type = EVENT_MOUSE_MOVE };
    e.x = mouse_x;
    e.y = mouse_y / scale;
    e.dx = mouse_x - old_x;
    e.dy = mouse_y / scale - old_y / scale;
    fb_hPostEvent(&e);
}
static void pointer_button(void *data, struct wl_pointer *pointer, uint32_t serial, uint32_t time, uint32_t button, uint32_t state) {
    (void)data;(void)pointer;(void)serial;(void)time;
    int btn = 0, is_press = (state == WL_POINTER_BUTTON_STATE_PRESSED);
    if (button == BTN_LEFT) btn = BUTTON_LEFT;
    else if (button == BTN_RIGHT) btn = BUTTON_RIGHT;
    else if (button == BTN_MIDDLE) btn = BUTTON_MIDDLE;
    if (!mouse_on || !btn) return;
    EVENT e = { .button = btn };
    if (is_press) {
        mouse_buttons |= btn;
        e.type = EVENT_MOUSE_BUTTON_PRESS;
        if (last_click_button == btn && time - last_click_time < DOUBLE_CLICK_TIME) {
            e.type = EVENT_MOUSE_DOUBLE_CLICK;
            last_click_button = 0;
        } else {
            last_click_button = btn;
            last_click_time = time;
        }
    } else {
        mouse_buttons &= ~btn;
        e.type = EVENT_MOUSE_BUTTON_RELEASE;
    }
    fb_hPostEvent(&e);
}
static void pointer_axis(void *data, struct wl_pointer *pointer, uint32_t time, uint32_t axis, wl_fixed_t value) {
    (void)data;(void)pointer;(void)time;
    if (!mouse_on || !value) return;
    if (axis == WL_POINTER_AXIS_VERTICAL_SCROLL) {
        mouse_z += value > 0 ? -1 : 1;
        EVENT e; memset(&e,0,sizeof(e));
        e.type = EVENT_MOUSE_WHEEL;
        e.z = mouse_z;
        fb_hPostEvent(&e);
    } else if (axis == WL_POINTER_AXIS_HORIZONTAL_SCROLL) {
        mouse_w += value > 0 ? 1 : -1;
        EVENT e; memset(&e,0,sizeof(e));
        e.type = EVENT_MOUSE_HWHEEL;
        e.w = mouse_w;
        fb_hPostEvent(&e);
    }
}
static const struct wl_pointer_listener pointer_listener = {
    .enter = pointer_enter,
    .leave = pointer_leave,
    .motion = pointer_motion,
    .button = pointer_button,
    .axis = pointer_axis,
};

/* keyboard */
static void keyboard_keymap(void *data, struct wl_keyboard *keyboard, uint32_t format, int32_t fd, uint32_t size) {
    (void)data;(void)keyboard;
    if (fb_wayland.xkb_state) xkb_state_unref(fb_wayland.xkb_state);
    if (fb_wayland.xkb_keymap) xkb_keymap_unref(fb_wayland.xkb_keymap);
    fb_wayland.xkb_state = NULL;
    fb_wayland.xkb_keymap = NULL;
    if (format == WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1 && size > 0) {
        char *map = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
        if (map != MAP_FAILED) {
            if (map[size - 1] == '\0')
                fb_wayland.xkb_keymap = xkb_keymap_new_from_string(fb_wayland.xkb_context,
                    map, XKB_KEYMAP_FORMAT_TEXT_V1, XKB_KEYMAP_COMPILE_NO_FLAGS);
            munmap(map, size);
            if (fb_wayland.xkb_keymap)
                fb_wayland.xkb_state = xkb_state_new(fb_wayland.xkb_keymap);
        }
    }
    close(fd);
}

/* Use the unshifted key for MultiKey/ScreenEvent scancodes and the current
 * keyboard state for character input. */
static int key_scancode(uint32_t key)
{
    const xkb_keysym_t *symbols;
    if (!fb_wayland.xkb_keymap ||
        xkb_keymap_key_get_syms_by_level(fb_wayland.xkb_keymap, key + 8, 0, 0, &symbols) != 1)
        return 0;
    return fb_hWaylandKeysymToScancode(symbols[0]);
}

/* Callback signature is dictated by struct wl_keyboard_listener. */
// cppcheck-suppress constParameterCallback
static void keyboard_enter(void *data, struct wl_keyboard *keyboard, uint32_t serial, struct wl_surface *surface, struct wl_array *keys) {
    (void)data;(void)keyboard;(void)serial;
    if (surface != fb_wayland.surface) return;
    has_focus = TRUE;
    memset(__fb_gfx->key, FALSE, 128);
    uint32_t *key;
    wl_array_for_each(key, keys) {
        int scancode = key_scancode(*key);
        if (scancode > 0 && scancode < 128) __fb_gfx->key[scancode] = TRUE;
    }
    EVENT e = { .type = EVENT_WINDOW_GOT_FOCUS };
    fb_hPostEvent(&e);
}
static void keyboard_leave(void *data, struct wl_keyboard *keyboard, uint32_t serial, struct wl_surface *surface) {
    (void)data;(void)keyboard;(void)serial;(void)surface;
    if (!has_focus) return;
    has_focus = FALSE;
    memset(__fb_gfx->key, FALSE, 128);
    EVENT e = { .type = EVENT_WINDOW_LOST_FOCUS };
    fb_hPostEvent(&e);
}
static void keyboard_key(void *data, struct wl_keyboard *keyboard, uint32_t serial, uint32_t time, uint32_t key, uint32_t state) {
    (void)data;(void)keyboard;(void)serial;(void)time;
    if (!has_focus || !fb_wayland.xkb_state) return;
    int scancode = key_scancode(key);
    int pressed = (state == WL_KEYBOARD_KEY_STATE_PRESSED);
    if (scancode > 0 && scancode < 128) __fb_gfx->key[scancode] = pressed;
    EVENT e = { .type = pressed ? EVENT_KEY_PRESS : EVENT_KEY_RELEASE, .scancode = scancode };
    if (pressed) {
        if (scancode == SC_ENTER && __fb_gfx->key[SC_ALT] && !(fb_wayland.flags & DRIVER_NO_SWITCH)) {
            fullscreen_requested = !fullscreen_requested;
            if (fullscreen_requested) xdg_toplevel_set_fullscreen(fb_wayland.toplevel, NULL);
            else xdg_toplevel_unset_fullscreen(fb_wayland.toplevel);
        } else {
            uint32_t character = xkb_state_key_get_utf32(fb_wayland.xkb_state, key + 8);
            int ascii = character > 0 && character < 127 ? character : 0;
            int extended = fb_hScancodeToExtendedKey(scancode);
            if (ascii) fb_hPostKey(ascii);
            else if (extended) fb_hPostKey(extended);
            e.ascii = ascii;
        }
    }
    fb_hPostEvent(&e);
}

static void keyboard_modifiers(void *data, struct wl_keyboard *keyboard, uint32_t serial, uint32_t mods_depressed, uint32_t mods_latched, uint32_t mods_locked, uint32_t group) {
    (void)data;(void)keyboard;(void)serial;
    if (fb_wayland.xkb_state) {
        xkb_state_update_mask(fb_wayland.xkb_state, mods_depressed, mods_latched, mods_locked, 0, 0, group);
    }
}
static void keyboard_repeat_info(void *data, struct wl_keyboard *keyboard, int32_t rate, int32_t delay) {
    (void)data;(void)keyboard;(void)rate;(void)delay;
}
static const struct wl_keyboard_listener keyboard_listener = {
    .keymap = keyboard_keymap,
    .enter = keyboard_enter,
    .leave = keyboard_leave,
    .key = keyboard_key,
    .modifiers = keyboard_modifiers,
    .repeat_info = keyboard_repeat_info,
};

/* seat capabilities */
static void seat_capabilities(void *data, struct wl_seat *seat, uint32_t caps) {
    (void)data;
    if (caps & WL_SEAT_CAPABILITY_POINTER) {
        if (!fb_wayland.pointer) {
            fb_wayland.pointer = wl_seat_get_pointer(seat);
            wl_pointer_add_listener(fb_wayland.pointer, &pointer_listener, NULL);
        }
    } else if (fb_wayland.pointer) {
        pointer_leave(NULL, fb_wayland.pointer, 0, fb_wayland.surface);
        wl_pointer_destroy(fb_wayland.pointer);
        fb_wayland.pointer = NULL;
    }
    if (caps & WL_SEAT_CAPABILITY_KEYBOARD) {
        if (!fb_wayland.keyboard) {
            fb_wayland.keyboard = wl_seat_get_keyboard(seat);
            wl_keyboard_add_listener(fb_wayland.keyboard, &keyboard_listener, NULL);
        }
    } else if (fb_wayland.keyboard) {
        keyboard_leave(NULL, fb_wayland.keyboard, 0, fb_wayland.surface);
        wl_keyboard_destroy(fb_wayland.keyboard);
        fb_wayland.keyboard = NULL;
    }
}
static void seat_name(void *data, struct wl_seat *seat, const char *name) { (void)data;(void)seat;(void)name; }

static int dispatch_events(void)
{
    struct wl_display *display = fb_wayland.display;
    while (wl_display_prepare_read(display) != 0) {
        if (wl_display_dispatch_pending(display) < 0) return -1;
    }
    int flushed = wl_display_flush(display);
    if (flushed < 0 && errno != EAGAIN) {
        wl_display_cancel_read(display);
        return -1;
    }
    struct pollfd pfd = { .fd = wl_display_get_fd(display), .events = POLLIN };
    int result = poll(&pfd, 1, 0);
    if (result > 0 && (pfd.revents & POLLIN)) {
        if (wl_display_read_events(display) < 0) return -1;
    } else {
        wl_display_cancel_read(display);
        if ((result < 0 && errno != EINTR) || (pfd.revents & (POLLERR | POLLHUP | POLLNVAL)))
            return -1;
    }
    return wl_display_dispatch_pending(display);
}

static void *window_thread(void *arg)
{
    (void)arg;
    fb_hWaylandLock();
    fb_wayland.is_running = !fb_wayland.init || !fb_wayland.init();
    wayland_ready = TRUE;
    pthread_cond_signal(&fb_wayland.cond);
    while (fb_wayland.is_running) {
        if (dispatch_events() < 0) {
            fb_wayland.is_running = FALSE;
            close_requested = TRUE;
            keyboard_leave(NULL, NULL, 0, fb_wayland.surface);
            pointer_leave(NULL, NULL, 0, fb_wayland.surface);
        }
        if (close_requested) {
            close_requested = FALSE;
            fb_hPostKey(KEY_QUIT);
            EVENT e = { .type = EVENT_WINDOW_CLOSE };
            fb_hPostEvent(&e);
        }
        if (fb_wayland.is_running && fb_wayland.update) fb_wayland.update();
        fb_hWaylandUnlock();
        usleep(16000);
        fb_hWaylandLock();
    }
    fb_hWaylandUnlock();
    return NULL;
}

/* A temporary query owns its output proxies and never changes the active
 * driver's registry, input state or compositor objects. */
typedef struct OUTPUTQUERY {
    struct wl_output **outputs;
    size_t count;
} OUTPUTQUERY;

static void query_output(void *data, struct wl_registry *registry, uint32_t name,
                         const char *interface, uint32_t version)
{
    OUTPUTQUERY *query = data;
    (void)version;
    if (strcmp(interface, wl_output_interface.name) == 0) {
        struct wl_output **outputs = realloc(query->outputs,
            (query->count + 1) * sizeof(*outputs));
        if (!outputs) return;
        query->outputs = outputs;
        struct wl_output *output = wl_registry_bind(registry, name, &wl_output_interface, 1);
        if (!output) return;
        query->outputs[query->count++] = output;
        wl_output_add_listener(output, &output_listener, NULL);
    }
}

static const struct wl_registry_listener query_listener = {
    .global = query_output,
    .global_remove = registry_global_remove,
};

/* A native session advertises its display through WAYLAND_DISPLAY or
 * WAYLAND_SOCKET. Avoid libwayland diagnostics on ordinary X11 sessions. */
int fb_hWaylandAvailable(void)
{
    const char *display = getenv("WAYLAND_DISPLAY");
    const char *socket = getenv("WAYLAND_SOCKET");
    return (display && *display) || (socket && *socket);
}

static int collect_modes(void)
{
    if (!fb_hWaylandAvailable()) return -1;
    struct wl_display *display = wl_display_connect(NULL);
    if (!display) return -1;
    struct wl_registry *registry = wl_display_get_registry(display);
    if (!registry) { wl_display_disconnect(display); return -1; }
    cur_w = cur_h = cur_refresh = 0;
    modes_count = 0;
    OUTPUTQUERY query = {0};
    wl_registry_add_listener(registry, &query_listener, &query);
    int status = wl_display_roundtrip(display);
    if (status >= 0) status = wl_display_roundtrip(display);
    for (size_t i = 0; i < query.count; ++i)
        wl_output_destroy(query.outputs[i]);
    free(query.outputs);
    wl_registry_destroy(registry);
    wl_display_disconnect(display);
    return status < 0 ? -1 : 0;
}

int fb_hWaylandInit(char *title, int w, int h, int depth, int refresh_rate, int flags) {
    (void)depth;
    cur_w = cur_h = cur_refresh = 0;
    modes_count = 0;
    close_requested = FALSE;
    cursor_serial = 0;
    has_focus = mouse_on = FALSE;
    cursor_shown = TRUE;
    mouse_x = mouse_y = -1;
    mouse_z = mouse_w = mouse_buttons = 0;
    last_click_button = 0;
    fb_wayland.w = w;
    fb_wayland.h = h;
    fb_wayland.flags = flags;
    fullscreen_requested = (flags & DRIVER_FULLSCREEN) != 0;
    fb_wayland.refresh_rate = refresh_rate;

    if (!fb_wayland.display) {
        if (!fb_hWaylandAvailable()) return -1;
        fb_wayland.display = wl_display_connect(NULL);
        if (!fb_wayland.display) return -1;
    }

    fb_wayland.xkb_context = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
    if (!fb_wayland.xkb_context) return -1;

    fb_wayland.registry = wl_display_get_registry(fb_wayland.display);
    if (!fb_wayland.registry) return -1;
    wl_registry_add_listener(fb_wayland.registry, &registry_listener, NULL);
    if (wl_display_roundtrip(fb_wayland.display) < 0 ||
        wl_display_roundtrip(fb_wayland.display) < 0 ||
        !fb_wayland.compositor || !fb_wayland.wm_base || !fb_wayland.shm)
        return -1;

    if (fb_wayland.shm) {
        fb_wayland.cursor_theme = wl_cursor_theme_load(NULL, 24, fb_wayland.shm);
        if (fb_wayland.cursor_theme)
            fb_wayland.cursor_left_ptr = wl_cursor_theme_get_cursor(fb_wayland.cursor_theme, "left_ptr");
    }
    if (fb_wayland.compositor)
        fb_wayland.cursor_surface = wl_compositor_create_surface(fb_wayland.compositor);

    if (fb_wayland.wm_base) {
        xdg_wm_base_add_listener(fb_wayland.wm_base, &wm_base_listener, NULL);
    }

    /* surface */
    fb_wayland.surface = wl_compositor_create_surface(fb_wayland.compositor);
    fb_wayland.xdg_surface = xdg_wm_base_get_xdg_surface(fb_wayland.wm_base, fb_wayland.surface);
    xdg_surface_add_listener(fb_wayland.xdg_surface, &xdg_surface_listener, NULL);
    fb_wayland.toplevel = xdg_surface_get_toplevel(fb_wayland.xdg_surface);
    xdg_toplevel_add_listener(fb_wayland.toplevel, &toplevel_listener, NULL);
    xdg_toplevel_set_title(fb_wayland.toplevel, title);
    xdg_toplevel_set_app_id(fb_wayland.toplevel, "freebasic");
    /* BASIC screen dimensions are fixed for the lifetime of SCREENRES. */
    xdg_toplevel_set_min_size(fb_wayland.toplevel, w, h);
    xdg_toplevel_set_max_size(fb_wayland.toplevel, w, h);

    if (fb_wayland.decoration_manager) {
        fb_wayland.toplevel_decoration = zxdg_decoration_manager_v1_get_toplevel_decoration(fb_wayland.decoration_manager, fb_wayland.toplevel);
        zxdg_toplevel_decoration_v1_set_mode(fb_wayland.toplevel_decoration, ZXDG_TOPLEVEL_DECORATION_V1_MODE_SERVER_SIDE);
    }

    if (flags & DRIVER_FULLSCREEN) {
        xdg_toplevel_set_fullscreen(fb_wayland.toplevel, NULL);
    }

    wl_surface_commit(fb_wayland.surface);
    configured = FALSE;
    while (!configured) {
        if (wl_display_roundtrip(fb_wayland.display) < 0)
            return -1;
    }

    /* seat already has listener; roundtrip to receive capabilities */
    if (fb_wayland.seat) {
        if (wl_display_roundtrip(fb_wayland.display) < 0) return -1;
    }
    if (fb_wayland.refresh_rate <= 0 && cur_refresh > 0) {
        fb_wayland.refresh_rate = cur_refresh;
    }

    if (pthread_mutex_init(&fb_wayland.mutex, NULL)) return -1;
    if (pthread_cond_init(&fb_wayland.cond, NULL)) {
        pthread_mutex_destroy(&fb_wayland.mutex);
        return -1;
    }
    fb_wayland.sync_initialized = TRUE;
    fb_hWaylandLock();
    wayland_ready = FALSE;
    if (pthread_create(&fb_wayland.thread, NULL, window_thread, NULL)) {
        fb_hWaylandUnlock();
        return -1;
    }
    fb_wayland.thread_started = TRUE;
    while (!wayland_ready) pthread_cond_wait(&fb_wayland.cond, &fb_wayland.mutex);
    int running = fb_wayland.is_running;
    fb_hWaylandUnlock();
    return running ? 0 : -1;
}

void fb_hWaylandStop(void)
{
    if (fb_wayland.thread_started) {
        fb_hWaylandLock();
        fb_wayland.is_running = FALSE;
        fb_hWaylandUnlock();
        pthread_join(fb_wayland.thread, NULL);
        fb_wayland.thread_started = FALSE;
    }
    if (fb_wayland.sync_initialized) {
        pthread_cond_destroy(&fb_wayland.cond);
        pthread_mutex_destroy(&fb_wayland.mutex);
        fb_wayland.sync_initialized = FALSE;
    }
}

void fb_hWaylandExit(void) {
    fb_hWaylandStop();
    if (fb_wayland.exit) {
        fb_wayland.exit();
        fb_wayland.exit = NULL;
    }
    /* cleanup toplevel/surface */
    if (fb_wayland.toplevel_decoration) { zxdg_toplevel_decoration_v1_destroy(fb_wayland.toplevel_decoration); fb_wayland.toplevel_decoration = NULL; }
    if (fb_wayland.toplevel) { xdg_toplevel_destroy(fb_wayland.toplevel); fb_wayland.toplevel = NULL; }
    if (fb_wayland.xdg_surface) { xdg_surface_destroy(fb_wayland.xdg_surface); fb_wayland.xdg_surface = NULL; }
    if (fb_wayland.surface) { wl_surface_destroy(fb_wayland.surface); fb_wayland.surface = NULL; }
    if (fb_wayland.cursor_surface) { wl_surface_destroy(fb_wayland.cursor_surface); fb_wayland.cursor_surface = NULL; }
    if (fb_wayland.cursor_theme) { wl_cursor_theme_destroy(fb_wayland.cursor_theme); fb_wayland.cursor_theme = NULL; }
    if (fb_wayland.pointer) { wl_pointer_destroy(fb_wayland.pointer); fb_wayland.pointer = NULL; }
    if (fb_wayland.keyboard) { wl_keyboard_destroy(fb_wayland.keyboard); fb_wayland.keyboard = NULL; }
    if (fb_wayland.xkb_state) { xkb_state_unref(fb_wayland.xkb_state); fb_wayland.xkb_state = NULL; }
    if (fb_wayland.xkb_keymap) { xkb_keymap_unref(fb_wayland.xkb_keymap); fb_wayland.xkb_keymap = NULL; }
    if (fb_wayland.xkb_context) { xkb_context_unref(fb_wayland.xkb_context); fb_wayland.xkb_context = NULL; }
    for (int i = 0; i < fb_wayland.num_outputs; i++) {
        if (fb_wayland.outputs[i]) wl_output_destroy(fb_wayland.outputs[i]);
    }
    free(fb_wayland.outputs); fb_wayland.outputs = NULL; fb_wayland.num_outputs = fb_wayland.cap_outputs = 0;
    free(modes_list); modes_list = NULL; modes_count = modes_cap = 0;
    if (fb_wayland.seat) { wl_seat_destroy(fb_wayland.seat); fb_wayland.seat = NULL; }
    if (fb_wayland.decoration_manager) { zxdg_decoration_manager_v1_destroy(fb_wayland.decoration_manager); fb_wayland.decoration_manager = NULL; }
    if (fb_wayland.wm_base) { xdg_wm_base_destroy(fb_wayland.wm_base); fb_wayland.wm_base = NULL; }
    if (fb_wayland.shm) { wl_shm_destroy(fb_wayland.shm); fb_wayland.shm = NULL; }
    if (fb_wayland.compositor) { wl_compositor_destroy(fb_wayland.compositor); fb_wayland.compositor = NULL; }
    if (fb_wayland.registry) { wl_registry_destroy(fb_wayland.registry); fb_wayland.registry = NULL; }
    if (fb_wayland.display) { wl_display_disconnect(fb_wayland.display); fb_wayland.display = NULL; }
}

void fb_hWaylandLock(void) {
    pthread_mutex_lock(&fb_wayland.mutex);
}

void fb_hWaylandUnlock(void) {
    pthread_mutex_unlock(&fb_wayland.mutex);
}

void fb_hWaylandSetPalette(int index, int r, int g, int b) {
    (void)index;(void)r;(void)g;(void)b;
}

void fb_hWaylandWaitVSync(void) {
    DRIVER_LOCK();
    int refresh = fb_wayland.refresh_rate > 0 ? fb_wayland.refresh_rate : 60;
    DRIVER_UNLOCK();
    fb_Delay(1000 / refresh);
}

int fb_hWaylandGetMouse(int *x, int *y, int *z, int *buttons, int *clip) {
    if (!mouse_on) return -1;
    if (x) *x = mouse_x;
    if (y) *y = mouse_y;
    if (z) *z = mouse_z;
    if (buttons) *buttons = mouse_buttons;
    if (clip) *clip = FALSE;
    return 0;
}

void fb_hWaylandSetMouse(int x, int y, int show, int clip) {
    (void)x; (void)y; (void)clip;
    /* The compositor owns pointer position and confinement. */
    if (show < 0 || (show > 0) == cursor_shown) return;
    cursor_shown = show > 0;
    if (!fb_wayland.pointer || !mouse_on) return;
    if (cursor_shown && fb_wayland.cursor_left_ptr) {
        struct wl_cursor_image *image = fb_wayland.cursor_left_ptr->images[0];
        struct wl_buffer *buffer = wl_cursor_image_get_buffer(image);
        wl_pointer_set_cursor(fb_wayland.pointer, cursor_serial, fb_wayland.cursor_surface,
            image->hotspot_x, image->hotspot_y);
        wl_surface_attach(fb_wayland.cursor_surface, buffer, 0, 0);
        wl_surface_damage(fb_wayland.cursor_surface, 0, 0, image->width, image->height);
        wl_surface_commit(fb_wayland.cursor_surface);
    } else {
        wl_pointer_set_cursor(fb_wayland.pointer, cursor_serial, NULL, 0, 0);
    }
}

void fb_hWaylandSetWindowTitle(char *title) {
    if (fb_wayland.toplevel) xdg_toplevel_set_title(fb_wayland.toplevel, title);
}

int fb_hWaylandSetWindowPos(int x, int y) {
    (void)x;(void)y;
    /* not supported */
    return -1;
}

int *fb_hWaylandFetchModes(int depth, int *size) {
    (void)depth;
    if ((depth != 8) && (depth != 15) && (depth != 16) && (depth != 24) && (depth != 32)) {
        if (size) *size = 0;
        return NULL;
    }
    if (!fb_wayland.display && collect_modes() < 0) {
        if (size) *size = 0;
        return NULL;
    }
    if (fb_wayland.display) DRIVER_LOCK();
    if (size) *size = modes_count / 2;
    int *arr = modes_count ? malloc(modes_count / 2 * sizeof(int)) : NULL;
    if (arr) {
        for (int i = 0; i < modes_count / 2; i++)
            arr[i] = (modes_list[i*2] << 16) | modes_list[i*2+1];
    } else if (size) *size = 0;
    if (fb_wayland.display) DRIVER_UNLOCK();
    return arr;
}

int fb_hWaylandScreenInfo(ssize_t *width, ssize_t *height, ssize_t *depth, ssize_t *refresh) {
    if (!fb_wayland.display && collect_modes() < 0)
        return -1;
    if (fb_wayland.display) DRIVER_LOCK();
    if (cur_w == 0) {
        /* fallback to first mode */
        if (modes_count >= 2) { cur_w = modes_list[0]; cur_h = modes_list[1]; }
    }
    if (width) *width = cur_w;
    if (height) *height = cur_h;
    if (depth) *depth = 32;
    if (refresh) *refresh = cur_refresh;
    if (fb_wayland.display) DRIVER_UNLOCK();
    return 0;
}

#endif
