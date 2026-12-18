#!/usr/bin/env bash
set -euo pipefail
ulimit -c 0
fbc=$(realpath "$1")
variant=$2
here=$(cd "$(dirname "$0")" && pwd)
work=$(mktemp -d)
server=
cleanup() {
    if [[ -n "$server" ]]; then
        kill "$server" 2>/dev/null || true
        wait "$server" 2>/dev/null || true
    fi
    if [[ ${1:-0} != 0 && -f "$work/server.log" ]]; then cat "$work/server.log"; fi
    rm -rf "$work"
}
trap 'cleanup $?' EXIT
export XDG_RUNTIME_DIR="$work/runtime"
mkdir -m 700 "$XDG_RUNTIME_DIR"
unset WAYLAND_SOCKET DISPLAY FBGFX
export WAYLAND_DISPLAY=wayland-qualification
protocols=$(pkg-config --variable=pkgdatadir wayland-protocols)
wayland-scanner server-header "$protocols/stable/xdg-shell/xdg-shell.xml" "$work/xdg-shell-server.h"
wayland-scanner private-code "$protocols/stable/xdg-shell/xdg-shell.xml" "$work/xdg-shell.c"
cc -std=c99 -Wall -Wextra -Werror -I "$work" "$here/compositor.c" "$work/xdg-shell.c" \
    $(pkg-config --cflags --libs wayland-server xkbcommon) -o "$work/compositor"
cc -std=c99 -Wall -Wextra -Werror -c "$here/resources.c" -o "$work/resources.o"
cp "$here/"*.bas "$work/"
"$fbc" "$work/runtime.bas" "$work/resources.o" -x "$work/runtime-probe"
wait_socket() {
    for attempt in {1..100}; do
        [[ -S "$XDG_RUNTIME_DIR/$WAYLAND_DISPLAY" ]] && return
        kill -0 "$server"
        sleep .1
    done
    return 1
}
"$work/compositor" "$WAYLAND_DISPLAY" > "$work/server.log" 2>&1 &
server=$!
wait_socket
timeout 30s env FBGFX=Wayland "$work/runtime-probe"
for attempt in {1..50}; do
    [[ $(grep -c 'qualified surface closed' "$work/server.log" || true) == 5 ]] && break
    kill -0 "$server"
    sleep .1
done
test "$(grep -c 'qualified surface closed' "$work/server.log")" = 5
kill -0 "$server"
kill "$server"
wait "$server" || true
server=
export WAYLAND_DISPLAY=wayland-disconnect
"$fbc" "$work/disconnect.bas" -x "$work/disconnect-probe"
"$work/compositor" "$WAYLAND_DISPLAY" disconnect > "$work/server.log" 2>&1 &
server=$!
wait_socket
timeout 15s env FBGFX=Wayland "$work/disconnect-probe"
wait "$server"
server=
export WAYLAND_DISPLAY=wayland-weston LIBGL_ALWAYS_SOFTWARE=1
"$fbc" "$work/weston.bas" -x "$work/weston-probe"
renderer=--use-pixman
if [[ "$variant" == full ]]; then renderer=--use-gl; fi
weston --backend=headless-backend.so "$renderer" --socket="$WAYLAND_DISPLAY" --idle-time=0 > "$work/server.log" 2>&1 &
server=$!
wait_socket
WAYLAND_DEBUG=client timeout 30s env FBGFX=Wayland "$work/weston-probe" 2> "$work/fullscreen.log"
# libwayland 1.26 prints object IDs with a # instead of @. The request name
# remains stable across versions. Require all five requests.
if [[ $(grep -c 'xdg_toplevel.*set_fullscreen(' "$work/fullscreen.log") != 5 ]]; then
    cat "$work/fullscreen.log" >&2
    exit 1
fi
if [[ "$variant" == full ]]; then
    "$fbc" "$work/egl.bas" -x "$work/egl-probe"
    timeout 30s env FBGFX=OpenGL "$work/egl-probe" || { code=$?; echo "EGL probe failed: $code" >&2; exit "$code"; }
fi
