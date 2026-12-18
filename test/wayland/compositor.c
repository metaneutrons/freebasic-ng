/* Deterministic local Wayland fixture. Retain the previous buffer until its
 * replacement is committed, and inspect pixels as a compositor would. */
#define _GNU_SOURCE
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <wayland-server.h>
#include <xkbcommon/xkbcommon.h>
#include "xdg-shell-server.h"

struct surface {
    struct wl_resource *resource, *xdg, *toplevel, *pending, *current, *frame;
    struct wl_event_source *timer;
    int stage, configured, fullscreen, width, height;
    uint32_t configure_serial, ack_serial, current_color, current_bottom;
};
static struct wl_display *display;
static struct wl_resource *keyboard, *pointer;
static struct surface *active;
static int keymap_fd;
static int disconnect_mode;
static size_t keymap_size;

static uint32_t serial(void) { return wl_display_next_serial(display); }
static void destroy(struct wl_client *client, struct wl_resource *resource)
{
    (void)client;
    wl_resource_destroy(resource);
}
static void configure(struct surface *s, int w, int h)
{
    struct wl_array states;
    wl_array_init(&states);
    if (s->fullscreen) *(uint32_t *)wl_array_add(&states, sizeof(uint32_t)) = XDG_TOPLEVEL_STATE_FULLSCREEN;
    xdg_toplevel_send_configure(s->toplevel, w, h, &states);
    s->configure_serial = serial();
    xdg_surface_send_configure(s->xdg, s->configure_serial);
    wl_array_release(&states);
}
static int frame_done(void *data)
{
    struct surface *s = data;
    if (s->frame) {
        wl_callback_send_done(s->frame, 1000);
        wl_resource_destroy(s->frame);
        s->frame = NULL;
    }
    return 0;
}
static void surface_destroyed(struct wl_resource *resource)
{
    struct surface *s = wl_resource_get_user_data(resource);
    if (s->timer) wl_event_source_remove(s->timer);
    if (s == active) {
        assert(s->stage == 4 || (disconnect_mode && s->stage == 1));
        puts("qualified surface closed");
        fflush(stdout);
        active = NULL;
    }
    free(s);
}
static void attach(struct wl_client *client, struct wl_resource *resource,
                   struct wl_resource *buffer, int32_t x, int32_t y)
{
    (void)client; (void)x; (void)y;
    struct surface *s = wl_resource_get_user_data(resource);
    s->pending = buffer;
}
static void damage(struct wl_client *client, struct wl_resource *resource,
                   int32_t x, int32_t y, int32_t w, int32_t h)
{
    (void)client; (void)resource; (void)x; (void)y; (void)w; (void)h;
}
static void frame(struct wl_client *client, struct wl_resource *resource, uint32_t id)
{
    struct surface *s = wl_resource_get_user_data(resource);
    assert(!s->frame);
    s->frame = wl_resource_create(client, &wl_callback_interface, 1, id);
}
static void region(struct wl_client *client, struct wl_resource *resource, struct wl_resource *r)
{
    (void)client; (void)resource; (void)r;
}
static uint32_t pixel(struct wl_shm_buffer *buffer, int x, int y)
{
    unsigned char *data = wl_shm_buffer_get_data(buffer);
    uint32_t result;
    memcpy(&result, data + y * wl_shm_buffer_get_stride(buffer) + x * 4, sizeof(result));
    return result & 0xFFFFFF;
}
static void press_key(uint32_t key, uint32_t state)
{
    wl_keyboard_send_key(keyboard, serial(), 1000, key, state);
}
static void send_button(uint32_t button, uint32_t state, uint32_t time)
{
    wl_pointer_send_button(pointer, serial(), time, button, state);
}
static void inspect(struct surface *s, struct wl_shm_buffer *buffer)
{
    assert(wl_shm_buffer_get_format(buffer) == WL_SHM_FORMAT_XRGB8888);
    assert(wl_shm_buffer_get_width(buffer) == s->width);
    assert(wl_shm_buffer_get_height(buffer) == s->height);
    wl_shm_buffer_begin_access(buffer);
    uint32_t color = pixel(buffer, 5, 5);
    uint32_t bottom = pixel(buffer, 5, s->height - 1);
    wl_shm_buffer_end_access(buffer);
    if (s->stage == 0 && color == 0xC82000) {
        assert(bottom == 0xC82000 && keyboard && pointer);
        struct wl_array keys;
        wl_array_init(&keys);
        wl_keyboard_send_enter(keyboard, serial(), s->resource, &keys);
        wl_array_release(&keys);
        wl_pointer_send_enter(pointer, serial(), s->resource, wl_fixed_from_int(8), wl_fixed_from_int(10));
        wl_pointer_send_motion(pointer, 1000, wl_fixed_from_int(25), wl_fixed_from_int(35));
        /* xkb modifier mask for left Shift in the US fixture keymap. */
        wl_keyboard_send_modifiers(keyboard, serial(), 1, 0, 0, 0);
        press_key(30, WL_KEYBOARD_KEY_STATE_PRESSED); /* A */
        send_button(0x110, WL_POINTER_BUTTON_STATE_PRESSED, 1000);
        wl_pointer_send_axis(pointer, 1000, WL_POINTER_AXIS_VERTICAL_SCROLL, wl_fixed_from_double(-0.5));
        wl_pointer_send_axis(pointer, 1000, WL_POINTER_AXIS_HORIZONTAL_SCROLL, wl_fixed_from_double(0.5));
        s->stage = 1;
    } else if (s->stage == 1 && color == 0x00C820) {
        /* Only the top rows changed: a second buffer must retain the bottom. */
        assert(bottom == 0xC82000);
        wl_keyboard_send_modifiers(keyboard, serial(), 0, 0, 0, 0);
        press_key(30, WL_KEYBOARD_KEY_STATE_RELEASED);
        send_button(0x110, WL_POINTER_BUTTON_STATE_RELEASED, 1050);
        send_button(0x110, WL_POINTER_BUTTON_STATE_PRESSED, 1100);
        send_button(0x110, WL_POINTER_BUTTON_STATE_RELEASED, 1150);
        send_button(0x111, WL_POINTER_BUTTON_STATE_PRESSED, 1200);
        send_button(0x111, WL_POINTER_BUTTON_STATE_RELEASED, 1250);
        press_key(56, WL_KEYBOARD_KEY_STATE_PRESSED); /* Alt */
        press_key(28, WL_KEYBOARD_KEY_STATE_PRESSED); /* Enter */
        press_key(28, WL_KEYBOARD_KEY_STATE_RELEASED);
        press_key(56, WL_KEYBOARD_KEY_STATE_RELEASED);
        s->stage = 2;
    } else if (s->stage == 2 && color == 0x2030C8) {
        assert(bottom == 0xC82000 && s->fullscreen);
        press_key(56, WL_KEYBOARD_KEY_STATE_PRESSED);
        press_key(28, WL_KEYBOARD_KEY_STATE_PRESSED);
        press_key(28, WL_KEYBOARD_KEY_STATE_RELEASED);
        press_key(56, WL_KEYBOARD_KEY_STATE_RELEASED);
        s->stage = 3;
    } else if (s->stage == 3 && color == 0xC820C8) {
        assert(bottom == 0xC82000 && !s->fullscreen);
        press_key(30, WL_KEYBOARD_KEY_STATE_PRESSED);
        wl_keyboard_send_leave(keyboard, serial(), s->resource);
        wl_pointer_send_leave(pointer, serial(), s->resource);
        xdg_toplevel_send_close(s->toplevel);
        s->stage = 4;
    }
}
static void commit(struct wl_client *client, struct wl_resource *resource)
{
    (void)client;
    struct surface *s = wl_resource_get_user_data(resource);
    if (s->xdg && !s->configured) {
        s->configured = 1;
        configure(s, s->fullscreen ? 800 : 0, s->fullscreen ? 600 : 0);
    }
    if (s->pending) {
        if (s->xdg) {
            assert(s->ack_serial == s->configure_serial);
            /* Holding the currently displayed buffer catches writes before release. */
            assert(!s->current || s->current != s->pending);
            struct wl_shm_buffer *buffer = wl_shm_buffer_get(s->pending);
            assert(buffer);
            if (s->current) {
                struct wl_shm_buffer *previous = wl_shm_buffer_get(s->current);
                assert(previous);
                wl_shm_buffer_begin_access(previous);
                assert(pixel(previous, 5, 5) == s->current_color);
                assert(pixel(previous, 5, s->height - 1) == s->current_bottom);
                wl_shm_buffer_end_access(previous);
                wl_buffer_send_release(s->current);
            }
            inspect(s, buffer);
            wl_shm_buffer_begin_access(buffer);
            s->current_color = pixel(buffer, 5, 5);
            s->current_bottom = pixel(buffer, 5, s->height - 1);
            wl_shm_buffer_end_access(buffer);
            s->current = s->pending;
        } else {
            wl_buffer_send_release(s->pending); /* cursor */
        }
        s->pending = NULL;
    }
    if (s->frame) wl_event_source_timer_update(s->timer, 120);
    if (disconnect_mode && s->stage == 1) {
        wl_display_flush_clients(display);
        wl_client_destroy(client);
        wl_display_terminate(display);
    }
}
static const struct wl_surface_interface surface_impl = {
    .destroy = destroy, .attach = attach, .damage = damage, .frame = frame,
    .set_opaque_region = region, .set_input_region = region, .commit = commit,
};
static void create_surface(struct wl_client *client, struct wl_resource *resource, uint32_t id)
{
    (void)resource;
    struct surface *s = calloc(1, sizeof(*s));
    assert(s);
    s->resource = wl_resource_create(client, &wl_surface_interface, 1, id);
    s->timer = wl_event_loop_add_timer(wl_display_get_event_loop(display), frame_done, s);
    wl_resource_set_implementation(s->resource, &surface_impl, s, surface_destroyed);
}
static const struct wl_compositor_interface compositor_impl = { .create_surface = create_surface };
static void bind_compositor(struct wl_client *client, void *data, uint32_t version, uint32_t id)
{
    (void)data; (void)version;
    wl_resource_set_implementation(wl_resource_create(client, &wl_compositor_interface, 1, id), &compositor_impl, NULL, NULL);
}
static void title(struct wl_client *client, struct wl_resource *resource, const char *value)
{
    (void)client; (void)resource; (void)value;
}
static void min_size(struct wl_client *client, struct wl_resource *resource, int32_t w, int32_t h)
{
    (void)client;
    struct surface *s = wl_resource_get_user_data(resource);
    s->width = w; s->height = h;
}
static void max_size(struct wl_client *client, struct wl_resource *resource, int32_t w, int32_t h)
{
    (void)client;
    const struct surface *s = wl_resource_get_user_data(resource);
    assert(w == s->width && h == s->height);
}
static void fullscreen(struct wl_client *client, struct wl_resource *resource, struct wl_resource *output)
{
    (void)client; (void)output;
    struct surface *s = wl_resource_get_user_data(resource);
    s->fullscreen = 1;
    if (s->configured) configure(s, 800, 600);
}
static void unfullscreen(struct wl_client *client, struct wl_resource *resource)
{
    (void)client;
    struct surface *s = wl_resource_get_user_data(resource);
    s->fullscreen = 0;
    configure(s, s->width, s->height);
}
static const struct xdg_toplevel_interface toplevel_impl = {
    .destroy = destroy, .set_title = title, .set_app_id = title,
    .set_min_size = min_size, .set_max_size = max_size,
    .set_fullscreen = fullscreen, .unset_fullscreen = unfullscreen,
};
static void get_toplevel(struct wl_client *client, struct wl_resource *resource, uint32_t id)
{
    struct surface *s = wl_resource_get_user_data(resource);
    s->toplevel = wl_resource_create(client, &xdg_toplevel_interface, 1, id);
    wl_resource_set_implementation(s->toplevel, &toplevel_impl, s, NULL);
    assert(!active);
    active = s;
}
static void ack_configure(struct wl_client *client, struct wl_resource *resource, uint32_t value)
{
    (void)client;
    struct surface *s = wl_resource_get_user_data(resource);
    s->ack_serial = value;
}
static const struct xdg_surface_interface xdg_surface_impl = {
    .destroy = destroy, .get_toplevel = get_toplevel, .ack_configure = ack_configure,
};
static void get_xdg_surface(struct wl_client *client, struct wl_resource *resource, uint32_t id, struct wl_resource *surface)
{
    (void)resource;
    struct surface *s = wl_resource_get_user_data(surface);
    s->xdg = wl_resource_create(client, &xdg_surface_interface, 1, id);
    wl_resource_set_implementation(s->xdg, &xdg_surface_impl, s, NULL);
}
static const struct xdg_wm_base_interface wm_impl = { .destroy = destroy, .get_xdg_surface = get_xdg_surface };
static void bind_wm(struct wl_client *client, void *data, uint32_t version, uint32_t id)
{
    (void)data; (void)version;
    wl_resource_set_implementation(wl_resource_create(client, &xdg_wm_base_interface, 1, id), &wm_impl, NULL, NULL);
}
static void cursor(struct wl_client *client, struct wl_resource *resource, uint32_t value,
                   struct wl_resource *surface, int32_t x, int32_t y)
{
    (void)client; (void)resource; (void)value; (void)surface; (void)x; (void)y;
}
static const struct wl_pointer_interface pointer_impl = { .set_cursor = cursor };
static void get_pointer(struct wl_client *client, struct wl_resource *resource, uint32_t id)
{
    (void)resource;
    pointer = wl_resource_create(client, &wl_pointer_interface, 1, id);
    wl_resource_set_implementation(pointer, &pointer_impl, NULL, NULL);
}
static void get_keyboard(struct wl_client *client, struct wl_resource *resource, uint32_t id)
{
    (void)resource;
    keyboard = wl_resource_create(client, &wl_keyboard_interface, 1, id);
    wl_resource_set_implementation(keyboard, NULL, NULL, NULL);
    wl_keyboard_send_keymap(keyboard, WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1, keymap_fd, keymap_size);
}
static const struct wl_seat_interface seat_impl = { .get_pointer = get_pointer, .get_keyboard = get_keyboard };
static void bind_seat(struct wl_client *client, void *data, uint32_t version, uint32_t id)
{
    (void)data; (void)version;
    struct wl_resource *seat = wl_resource_create(client, &wl_seat_interface, 1, id);
    wl_resource_set_implementation(seat, &seat_impl, NULL, NULL);
    wl_seat_send_capabilities(seat, WL_SEAT_CAPABILITY_POINTER | WL_SEAT_CAPABILITY_KEYBOARD);
}
static void bind_output(struct wl_client *client, void *data, uint32_t version, uint32_t id)
{
    (void)data; (void)version;
    struct wl_resource *output = wl_resource_create(client, &wl_output_interface, 1, id);
    wl_output_send_geometry(output, 0, 0, 200, 150, WL_OUTPUT_SUBPIXEL_UNKNOWN, "Test", "Virtual", WL_OUTPUT_TRANSFORM_NORMAL);
    wl_output_send_mode(output, WL_OUTPUT_MODE_CURRENT | WL_OUTPUT_MODE_PREFERRED, 800, 600, 60000);
}
int main(int argc, char **argv)
{
    assert(argc == 2 || argc == 3);
    disconnect_mode = argc == 3;
    display = wl_display_create();
    assert(display);
    assert(wl_display_init_shm(display) == 0);
    assert(wl_global_create(display, &wl_compositor_interface, 1, NULL, bind_compositor));
    assert(wl_global_create(display, &xdg_wm_base_interface, 1, NULL, bind_wm));
    assert(wl_global_create(display, &wl_seat_interface, 1, NULL, bind_seat));
    assert(wl_global_create(display, &wl_output_interface, 1, NULL, bind_output));
    struct xkb_context *context = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
    struct xkb_rule_names names = { .layout = "us" };
    struct xkb_keymap *keymap = xkb_keymap_new_from_names(context, &names, XKB_KEYMAP_COMPILE_NO_FLAGS);
    assert(keymap);
    char *text = xkb_keymap_get_as_string(keymap, XKB_KEYMAP_FORMAT_TEXT_V1);
    assert(text);
    keymap_size = strnlen(text, 1024 * 1024) + 1;
    assert(keymap_size <= 1024 * 1024);
    keymap_fd = memfd_create("wayland-test-keymap", MFD_CLOEXEC);
    if (keymap_fd < 0 || write(keymap_fd, text, keymap_size) != (ssize_t)keymap_size)
        return 1;
    free(text);
    xkb_keymap_unref(keymap);
    xkb_context_unref(context);
    if (wl_display_add_socket(display, argv[1]) != 0) return 1;
    wl_display_run(display);
    close(keymap_fd);
    wl_display_destroy(display);
    return 0;
}
