#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$0")/.."
deb=$(realpath "$1")
profile=$2
contract=$3
. tools/metadata.sh
version=$(<VERSION)
[[ $profile == portable ]] || version+='+native1'
[[ $(dpkg-deb -f "$deb" Package) == "${repository,,}" ]]
[[ $(dpkg-deb -f "$deb" Version) == "$version" ]]
[[ $(dpkg-deb -f "$deb" X-Infiltrator-Native-Profile) == "$profile" ]]
[[ $(dpkg-deb -f "$deb" X-Infiltrator-Source-Revision) == "$(git rev-parse HEAD)" ]]
[[ $(dpkg-deb -f "$deb" X-Infiltrator-LTO) == enabled ]]
pgo=disabled
[[ $profile != aggressive ]] || pgo=trained-two-pass
[[ $(dpkg-deb -f "$deb" X-Infiltrator-PGO) == "$pgo" ]]
[[ -z $(dpkg-deb -f "$deb" Depends Pre-Depends Recommends Suggests Enhances Provides Conflicts Breaks) ]]
[[ $(dpkg-deb -f "$deb" Architecture) == "$(dpkg --print-architecture)" ]]
[[ $(dpkg-deb -f "$deb" X-Infiltrator-Common-Revision) == "$(git rev-parse HEAD:common)" ]]
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
dpkg-deb -R "$deb" "$work"
[[ -z $(find "$work" ! -type d ! -type f -print -quit) ]]
[[ $(find "$work/DEBIAN" -mindepth 1 -printf '%P\n') == control ]]
so="$work/System/Libraries/Clocks/$installed_name.so"
pdf="$work/System/Resources/Manuals/Clocks/$installed_name.pdf"
[[ $(find "$work" -path "$work/DEBIAN" -prune -o -type f -print | wc -l) == 2 ]]
[[ -f $so && -f $pdf && $(head -c 5 "$pdf") == '%PDF-' && $(stat -c %a "$pdf") == 644 ]]
[[ -z $(find "$work/System/Resources/Manuals/Clocks" -mindepth 1 -type d -print -quit) ]]
dpkg-deb --fsys-tarfile "$deb" | tar --numeric-owner -tvf - | awk '$2 != "0/0" { bad=1 } END { exit (bad || !NR) }'
cmp docs/GUIDE.pdf "$pdf"
[[ $(stat -c %a "$so") == 644 ]]
[[ $(dpkg-deb -f "$deb" X-Infiltrator-Resource-SHA256) == "$(sha256sum "$so" | cut -d' ' -f1)" ]]
bash tools/check-elf.sh "$so"
# Check for ICU, including strings that a dynamic loader
# could use even in the absence of a DT_NEEDED record.
{
    dpkg-deb -f "$deb" Depends Pre-Depends
    readelf -dW "$so"
    strings -a "$so"
} > "$work/dependencies"
if grep -Ei 'libicu|icu-i18n|ucal_open|udat_format' "$work/dependencies"; then
    echo "Unexpected ICU reference in $deb" >&2
    exit 1
fi
echo "Verified clock without ICU in $(basename "$deb")"
"$contract" "$so"
"$contract" "$so" --model
printf 'Package passed, %s, no runtime packages required\n' "$profile"
