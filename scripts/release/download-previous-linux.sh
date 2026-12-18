#!/usr/bin/env bash
# Download an immutable, earlier stable release (including its AUR recipes).
set -euo pipefail
version=$1
host=$2
output=$3
case "$host" in
  linux-x86_64) architecture=amd64 ;;
  linux-aarch64) architecture=arm64 ;;
  *) exit 1 ;;
esac
repo=${GITHUB_REPOSITORY:-metaneutrons/freebasic-ng}
previous_tag=$(gh api --paginate "repos/$repo/releases?per_page=100" \
  --jq '.[] | select(.draft | not) | select(.prerelease | not) | .tag_name | select(test("^v[0-9]+\\.[0-9]+\\.[0-9]+$"))' |
  sed 's/^v//' | sort -V | awk -v target="$version" '
    BEGIN {split(target,t,".")}
    {split($0,v,"."); if (v[1]+0<t[1]+0 || (v[1]+0==t[1]+0 && (v[2]+0<t[2]+0 || (v[2]+0==t[2]+0 && v[3]+0<t[3]+0)))) result=$0}
    END {if (result=="") exit 1; print "v" result}')
previous_version=${previous_tag#v}
mkdir -p "$output"
gh release download "$previous_tag" --repo "$repo" --dir "$output" \
  --pattern "freebasic-ng-${previous_version}-${host}.tar.xz" \
  --pattern "freebasic-ng_${previous_version}-1_${architecture}.deb" \
  --pattern "freebasic-ng-${previous_version}-source.tar.gz" \
  --pattern PKGBUILD.freebasic-ng --pattern PKGBUILD.freebasic-ng-bin --pattern SHA256SUMS
# Validate the selected files against the public checksum inventory.
(cd "$output" && sha256sum --check --ignore-missing SHA256SUMS)
