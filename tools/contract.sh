#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
. tools/metadata.sh
version=$(<VERSION)
[[ $GITHUB_SHA =~ ^[0-9a-f]{40}$ && $version =~ ^[0-9]+[.][0-9]+[.][0-9]+$ ]] || exit 1
directory=${1:-dist}
files=("$directory"/*.deb "$directory"/*.run)
((${#files[@]} == 2)) || exit 1
printf '{"commit":"%s","version":"%s","name":"%s","assets":{' "$GITHUB_SHA" "$version" "$name"
sep=
for file in "${files[@]}"; do
  [[ -f $file && ! -L $file && -s $file && ${file##*/} =~ ^[A-Za-z0-9._+-]+$ ]] || exit 1
  sum=$(sha256sum "$file")
  printf '%s"%s":"%s"' "$sep" "${file##*/}" "${sum%% *}"
  sep=,
done
printf '}}\n'
