#!/usr/bin/env bash
# Run in a test environment with Weston and Xvfb installed.
set -euo pipefail
fbc=$(realpath "$1")
source_file=$(realpath "$(dirname "$0")/wayland-driver-smoke.bas")
work=$(mktemp -d)
compositor=
cleanup() {
    if [[ -n "$compositor" ]]; then
        kill "$compositor" 2>/dev/null || true
        wait "$compositor" 2>/dev/null || true
    fi
    rm -rf "$work"
}
trap cleanup EXIT
export XDG_RUNTIME_DIR="$work/runtime"
mkdir -m 700 "$XDG_RUNTIME_DIR"
unset WAYLAND_SOCKET DISPLAY FBGFX
export WAYLAND_DISPLAY=wayland-smoke
cp "$source_file" "$work/probe.bas"
"$fbc" "$work/probe.bas" -x "$work/probe"
weston --backend=headless-backend.so --socket="$WAYLAND_DISPLAY" --idle-time=0 > "$work/weston.log" 2>&1 &
compositor=$!
for attempt in {1..50}; do
    [[ -S "$XDG_RUNTIME_DIR/$WAYLAND_DISPLAY" ]] && break
    kill -0 "$compositor"
    sleep .2
done
if [[ ! -S "$XDG_RUNTIME_DIR/$WAYLAND_DISPLAY" ]]; then
    cat "$work/weston.log"
    exit 1
fi
test "$(timeout 15s env FBGFX=Wayland "$work/probe")" = Wayland
test "$(timeout 15s "$work/probe")" = Wayland
kill "$compositor"
wait "$compositor" || true
compositor=
unset WAYLAND_DISPLAY
# xvfb-run allocates an isolated display and cleans up after itself.
test "$(timeout 20s xvfb-run -a "$work/probe")" = X11
test "$(timeout 20s xvfb-run -a env FBGFX=Wayland "$work/probe")" = X11
test "$(timeout 20s xvfb-run -a env WAYLAND_DISPLAY=missing-wayland-socket "$work/probe")" = X11
echo "Wayland selection and X11 fallback passed"
