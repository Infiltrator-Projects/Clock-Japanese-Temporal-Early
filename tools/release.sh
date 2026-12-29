#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$0")/.."
. common/tools/temporal-metadata.sh
version=$(<VERSION)
source_rev=$(git rev-parse --verify HEAD)
pin=$(git rev-parse HEAD:common)
[[ $pin == "$(awk '$1 == "COMMON_REVISION" {print $3}' Makefile)" ]]
[[ $pin =~ ^[0-9a-f]{40}$ && $source_rev =~ ^[0-9a-f]{40}$ ]]
[[ $(git config -f .gitmodules --get submodule.common.url) == https://github.com/Infiltrator-Projects/Libraries.git ]]
git diff --quiet HEAD --ignore-submodules=none
mkdir -p dist
[[ -z $(find dist -mindepth 1 -print -quit) ]] || { echo 'Use an empty dist directory for release' >&2; exit 1; }
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
bash tools/package.sh portable "$work"
run="$work/${repository,,}-$version-native-installer.run"
sed -e "s/@REVISION@/$source_rev/g" -e "s/@COMMON@/$pin/g" -e "s/@VERSION@/$version/g" tools/installer.in > "$run"
bash -n "$run"
[[ $(wc -c < "$run") -lt 16384 ]]
chmod 0755 "$run"
"$run" --help
mv "$work"/*.deb "$run" dist/
[[ $(find dist -type f | wc -l) == 2 ]]
