#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# The clock's ELF has no NEEDED entries, so the package also has no Depends.
# Compiler tools and the Common consumer are confined to the build tree.
set -euo pipefail
export LC_ALL=C
cd "$(dirname "$0")/.."
. common/tools/temporal-metadata.sh
profile=${1:?profile required}
output=${2:?output path required}
case $profile in
  portable) [[ $(dpkg --print-architecture) == amd64 ]] || { echo 'Portable build needs amd64' >&2; exit 1; };;
  native|aggressive) ;;
  *) exit 2;;
esac
version=$(<VERSION)
[[ $version =~ ^[0-9]+[.][0-9]+[.][0-9]+$ ]]
revision=$(git rev-parse --verify HEAD)
[[ $(bash common/clock-tools/source-revision.sh) == "$revision" ]]
git diff --quiet HEAD --ignore-submodules=none
[[ $profile == portable ]] || version+='+native1'
build="build/$profile"
make --no-print-directory BUILD_DIR="$build" PROFILE="$profile" check
mkdir -p "$output"
output=$(realpath "$output")
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
root=$work/root
lib="$root/System/Resources/Clocks/$name.so"
manual="$root/System/Resources/Documentation/$repository.pdf"
mkdir -p "$root/DEBIAN"
install -Dm644 "$build/$name.so" "$lib"
strip --strip-unneeded "$lib"
bash common/clock-tools/guide.sh "$manual"
bash tools/check-elf.sh "$lib"
arch=$(dpkg --print-architecture)
package="infiltrator-${repository,,}"
pgo=disabled
if [[ $profile == aggressive ]]; then pgo=trained-two-pass; fi
flags=$(<"$build/.compile-options")
cat > "$root/DEBIAN/control" <<CONTROL
Package: $package
Version: $version
Architecture: $arch
Section: libs
Priority: optional
Maintainer: Infiltrator Projects <noreply@infiltrator-projects.invalid>
Replaces: infiltrator-calendar-resources
Homepage: https://github.com/Infiltrator-Projects/$repository
X-Infiltrator-Source-Revision: $revision
X-Infiltrator-Common-Revision: $(git rev-parse HEAD:common)
X-Infiltrator-Native-Profile: $profile
X-Infiltrator-LTO: enabled
X-Infiltrator-PGO: $pgo
X-Infiltrator-Cflags: $flags
X-Infiltrator-Resource-SHA256: $(sha256sum "$lib" | cut -d' ' -f1)
Description: $name temporal clock resource
 Self-contained C++20 clock and illustrated reading guide.
CONTROL
export SOURCE_DATE_EPOCH=$(git show -s --format=%ct HEAD)
deb="${package}_${version}_${arch}.deb"
dpkg-deb --root-owner-group -Zxz --build "$root" "$work/$deb"
bash tools/check-package.sh "$work/$deb" "$profile" "$build/clock-contract"
mv "$work/$deb" "$output/$deb"
printf 'Qualified %s\n' "$output/$deb"
