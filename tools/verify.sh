#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
so=$(realpath "$1")
test -x "$2"
sha256sum --check --quiet docs/PROVIDER.sha256
bash tools/check-elf.sh "$so"
for group in reference accuracy; do
    path=tests/$group-cases.json
    [[ -s $path && -s $path.args ]]
    expected=84
    if [[ $group == accuracy ]]; then expected=80; fi
    [[ $(head -1 "$path.args") == "$expected" ]]
done
bash common/clock-tools/check.sh "$so"
"$2" "$so"
