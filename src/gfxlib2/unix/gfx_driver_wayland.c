#define _GNU_SOURCE
#include <time.h>
#include <stdio.h>
/* Wayland gfx driver (software rendering) */

#ifndef DISABLE_WAYLAND

#include "../fb_gfx.h"
#include "fb_gfx_wayland.h"
#include <sys/mman.h>
#include <fcntl.h>
#include <limits.h>
#include <unistd.h>

static int driver_init(char *title, int w, int h, int depth, int refresh_rate, int flags);

const GFXDRIVER fb_gfxDriverWayland =
{
	"Wayland",              /* char *name; */
	driver_init,            /* int (*init)(...); */
	fb_hWaylandExit,        /* void (*exit)(void); */
	fb_hWaylandLock,        /* void (*lock)(void); */
	fb_hWaylandUnlock,      /* void (*unlock)(void); */
	fb_hWaylandSetPalette,  /* void (*set_palette)(...); */
	fb_hWaylandWaitVSync,   /* void (*wait_vsync)(void); */
	fb_hWaylandGetMouse,    /* int (*get_mouse)(...); */
	fb_hWaylandSetMouse,    /* void (*set_mouse)(...); */
	fb_hWaylandSetWindowTitle, /* void (*set_window_title)(...); */
	fb_hWaylandSetWindowPos,/* int (*set_window_pos)(...); */
	fb_hWaylandFetchModes,  /* int *(*fetch_modes)(...); */
	NULL,                   /* void (*flip)(void); */
	NULL,                   /* void (*poll_events)(void); */
	NULL                    /* void (*update)(void); */
};

static void *shm_data_ptr;
static size_t shm_size_val;
static BLITTER *blitter;
static struct wl_callback *frame_callback;
static struct {
    struct wl_buffer *buffer;
    unsigned char *pixels;
    int busy;
} buffers[2];
static struct wl_shm_pool *pool;

static void frame_done(void *data, struct wl_callback *cb, uint32_t time)
{
    (void)data; (void)time;
    wl_callback_destroy(cb);
    frame_callback = NULL;
}

static void buffer_release(void *data, struct wl_buffer *buffer)
{
    (void)buffer;
    *(int *)data = FALSE;
}

static const struct wl_callback_listener frame_listener = { .done = frame_done };
static const struct wl_buffer_listener buffer_listener = { .release = buffer_release };

static int wayland_init(void)
{
    blitter = fb_hGetBlitter(32, FALSE);
    if (!blitter || fb_wayland.w <= 0 || fb_wayland.h <= 0 ||
        fb_wayland.w > INT_MAX / 4 ||
        fb_wayland.h > INT_MAX / (fb_wayland.w * 4) / 2)
        return -1;

    size_t size = (size_t)fb_wayland.w * fb_wayland.h * 4;
    int fd = memfd_create("fbgfx", MFD_CLOEXEC);
    if (fd < 0) return -1;
    if (ftruncate(fd, size * 2) < 0) {
        close(fd);
        return -1;
    }
    shm_data_ptr = mmap(NULL, size * 2, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (shm_data_ptr == MAP_FAILED) {
        shm_data_ptr = NULL;
        close(fd);
        return -1;
    }
    shm_size_val = size * 2;
    pool = wl_shm_create_pool(fb_wayland.shm, fd, (int)shm_size_val);
    close(fd);
    if (!pool) return -1;
    for (int i = 0; i < 2; ++i) {
        buffers[i].buffer = wl_shm_pool_create_buffer(pool, (int)(i * size),
            fb_wayland.w, fb_wayland.h, fb_wayland.w * 4, WL_SHM_FORMAT_XRGB8888);
        if (!buffers[i].buffer) return -1;
        buffers[i].pixels = (unsigned char *)shm_data_ptr + i * size;
        wl_buffer_add_listener(buffers[i].buffer, &buffer_listener, &buffers[i].busy);
    }
    wl_shm_pool_destroy(pool);
    pool = NULL;
    return 0;
}

static void wayland_exit(void)
{
    if (frame_callback) {
        wl_callback_destroy(frame_callback);
        frame_callback = NULL;
    }
    for (int i = 0; i < 2; ++i) {
        if (buffers[i].buffer) wl_buffer_destroy(buffers[i].buffer);
    }
    memset(buffers, 0, sizeof(buffers));
    if (pool) {
        wl_shm_pool_destroy(pool);
        pool = NULL;
    }
    if (shm_data_ptr) {
        munmap(shm_data_ptr, shm_size_val);
        shm_data_ptr = NULL;
    }
}

static void wayland_update(void)
{
    /* A frame callback regulates presentation; buffer release controls when
     * the memory may be written again. Preserve dirty rows until both allow it. */
    if (frame_callback) return;
    int i;
    for (i = 0; i < 2; ++i)
        if (buffers[i].buffer && !buffers[i].busy) break;
    if (i == 2) return;
    int rows = __fb_gfx->h;
    int dirty = FALSE;
    for (int y = 0; y < rows; ++y)
        if (__fb_gfx->dirty[y]) { dirty = TRUE; break; }
    if (!dirty) return;

    /* Each reusable buffer may contain a different previous frame. */
    frame_callback = wl_surface_frame(fb_wayland.surface);
    if (!frame_callback) return;
    wl_callback_add_listener(frame_callback, &frame_listener, NULL);
    fb_hMemSet(__fb_gfx->dirty, TRUE, rows);
    blitter(buffers[i].pixels, fb_wayland.w * 4);
    wl_surface_attach(fb_wayland.surface, buffers[i].buffer, 0, 0);
    wl_surface_damage(fb_wayland.surface, 0, 0, fb_wayland.w, fb_wayland.h);
    buffers[i].busy = TRUE;
    wl_surface_commit(fb_wayland.surface);
    fb_hMemSet(__fb_gfx->dirty, FALSE, rows);
}

static int driver_init(char *title, int w, int h, int depth_arg, int refresh_rate, int flags) {
    int depth = MAX(8, depth_arg);
    if (flags & DRIVER_OPENGL) return -1;
    fb_hMemSet(&fb_wayland, 0, sizeof(fb_wayland));
    fb_wayland.init = wayland_init;
    fb_wayland.exit = wayland_exit;
    fb_wayland.update = wayland_update;
    return fb_hWaylandInit(title, w, h, depth, refresh_rate, flags);
}

#endif
