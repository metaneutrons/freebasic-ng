#!/usr/bin/env bash
set -euo pipefail
candidate=$(realpath "$1")
previous=$(realpath "$2")
version=$3
source_dir=$(cd "$(dirname "$0")/../.." && pwd)
work=$(mktemp -d /tmp/freebasic-ng-aur.XXXXXX)
chmod 755 "$work"
trap 'rm -rf "$work"' EXIT
# Build tools and signing infrastructure only. Runtime dependencies are resolved
# by makepkg/pacman from the generated recipes.
sed -i '/^#DisableSandboxFilesystem/a DisableSandboxFilesystem\nDisableSandboxSyscalls' /etc/pacman.conf
pacman -Syu --noconfirm --needed base-devel ca-certificates git sudo
useradd --create-home builder
printf '%s\n' 'builder ALL=(root) NOPASSWD: /usr/bin/pacman' > /etc/sudoers.d/freebasic-ng-qualification
chmod 0440 /etc/sudoers.d/freebasic-ng-qualification
# Rewrite only the URL prefix, preserving the measured inputs and hashes.
build_package() {
  local directory=$1 assets=$2 package_name=$3 expected_version=$4
  install -d -o builder -g builder "$directory"
  sed -E "s#https://github.com/[^/]+/[^/]+/releases/download/[^/]+#file://$assets#g" \
    "$assets/PKGBUILD.$package_name" > "$directory/PKGBUILD"
  chown builder:builder "$directory/PKGBUILD"
  runuser -u builder -- bash -c 'cd "$1" && makepkg --syncdeps --cleanbuild --noconfirm' bash "$directory" >&2
  local packages=()
  mapfile -t packages < <(find "$directory" -maxdepth 1 -type f -name "${package_name}-${expected_version}-*.pkg.tar.*" ! -name '*debug*' | sort)
  test "${#packages[@]}" = 1
  printf '%s\n' "${packages[0]}"
}
record_owned_files() {
  pacman -Qql "$1" | while IFS= read -r owned; do
    if [[ -f "$owned" || -L "$owned" ]]; then printf '%s\n' "$owned"; fi
  done | LC_ALL=C sort -u
}
previous_version=$(sed -n 's/^pkgver=//p' "$previous/PKGBUILD.freebasic-ng")
[[ "$previous_version" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]
test "$(vercmp "$previous_version" "$version")" = -1
for package_name in freebasic-ng freebasic-ng-bin; do
  old_package=$(build_package "$work/old-$package_name" "$previous" "$package_name" "$previous_version")
  new_package=$(build_package "$work/new-$package_name" "$candidate" "$package_name" "$version")
  pacman -U --noconfirm "$old_package"
  record_owned_files "$package_name" > "$work/previous-files"
  pacman -U --noconfirm "$new_package"
  pacman -Q "$package_name" | grep -Fx "$package_name $version-1"
  pacman -Qk "$package_name"
  record_owned_files "$package_name" > "$work/current-files"
  while IFS= read -r orphan; do
    [[ ! -e "$orphan" && ! -L "$orphan" ]] || { echo "Upgrade left unowned file $orphan" >&2; exit 1; }
  done < <(comm -23 "$work/previous-files" "$work/current-files")
  # Build dependencies may have installed these libraries already. Assert that
  # the package records the direct dependencies as well as being linkable.
  bsdtar -xOf "$new_package" .PKGINFO > "$work/current-package-info"
  for dependency in wayland libxkbcommon libglvnd mesa; do
    grep -Fx "depend = $dependency" "$work/current-package-info"
  done
  pacman -S --noconfirm --needed python pkgconf wayland-protocols weston xorg-server-xvfb xorg-xauth
  bash "$source_dir/scripts/release/qualify-linux-install.sh" /usr "linux-$(uname -m)"
  pacman -Rdd --noconfirm "$package_name"
  pacman -U --noconfirm "$new_package"
  bash "$source_dir/scripts/release/qualify-linux-install.sh" /usr "linux-$(uname -m)"
  pacman -Rdd --noconfirm "$package_name"
done
