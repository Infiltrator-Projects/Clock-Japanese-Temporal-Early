#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$0")/.."
deb=$(realpath "$1")
profile=$2
contract=$3
. common/tools/temporal-metadata.sh
# Keep the family's package checks. Then repeat provider-specific qualification
# on the bytes actually extracted from the finished Debian archive.
bash common/clock-tools/check-package.sh "$deb" "$profile"
[[ -z $(dpkg-deb -f "$deb" Depends) && -z $(dpkg-deb -f "$deb" Pre-Depends) ]]
[[ $(dpkg-deb -f "$deb" Architecture) == "$(dpkg --print-architecture)" ]]
[[ $(dpkg-deb -f "$deb" X-Infiltrator-Common-Revision) == "$(git rev-parse HEAD:common)" ]]
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
dpkg-deb -R "$deb" "$work"
[[ -z $(find "$work" ! -type d ! -type f -print -quit) ]]
[[ $(find "$work/DEBIAN" -mindepth 1 -printf '%P\n') == control ]]
so="$work/System/Resources/Clocks/$name.so"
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
