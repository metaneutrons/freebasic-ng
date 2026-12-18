#!/usr/bin/env bash
# Run inside a fresh Bookworm container. Install only the candidate's declared
# dependencies first and check native linking before installing test tools.
set -euo pipefail
candidate=$1
previous=${2:-}
source_dir=$(cd "$(dirname "$0")/../.." && pwd)
case "$(dpkg --print-architecture)" in
  amd64) host=linux-x86_64 ;;
  arm64) host=linux-aarch64 ;;
  *) exit 1 ;;
esac
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
record_owned_files() {
  dpkg-query -L freebasic-ng | while IFS= read -r owned; do
    if [[ -f "$owned" || -L "$owned" ]]; then printf '%s\n' "$owned"; fi
  done | LC_ALL=C sort -u
}
# Minimal Bookworm images exclude documentation during dpkg unpack. Restore
# the package-owned documentation so upgrade/integrity checks cover every file.
printf '%s\n' 'path-include /usr/share/doc/freebasic-ng/*' > /etc/dpkg/dpkg.cfg.d/zz-freebasic-ng-qualification
apt-get update
if [[ -n "$previous" ]]; then
  apt-get install -y --no-install-recommends "$previous"
  record_owned_files > "$work/previous-files"
  dpkg --compare-versions "$(dpkg-query -W -f='${Version}' freebasic-ng)" lt "$(dpkg-deb -f "$candidate" Version)"
fi
apt-get install -y --no-install-recommends "$candidate"
test "$(dpkg-query -W -f='${Version}' freebasic-ng)" = "$(dpkg-deb -f "$candidate" Version)"
test -z "$(dpkg --verify freebasic-ng)"
if [[ -n "$previous" ]]; then
  record_owned_files > "$work/current-files"
  while IFS= read -r orphan; do
    [[ ! -e "$orphan" && ! -L "$orphan" ]] || { echo "Upgrade left unowned file $orphan" >&2; exit 1; }
  done < <(comm -23 "$work/previous-files" "$work/current-files")
fi
# Run this before installing the fixture dependencies, to catch missing Depends.
for dependency in libwayland-dev libxkbcommon-dev libegl-dev libegl-mesa0 libgl1-mesa-dri; do
  test "$(dpkg-query -W -f='${db:Status-Status}' "$dependency")" = installed
done
printf 'ScreenRes 160, 120, 32\nScreen 0\n' > "$work/graphics.bas"
for flags in '' '-mt' '-pic' '-mt -pic'; do
  # Intentional splitting: these are the fixed compiler option combinations.
  fbc $flags "$work/graphics.bas" -x "$work/graphics"
done
apt-get install -y --no-install-recommends python3 pkg-config wayland-protocols weston xvfb xauth
bash "$source_dir/scripts/release/qualify-linux-install.sh" /usr "$host"
