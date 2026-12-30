#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
so=$(realpath "${1:?Module required}")
contract=$(realpath "${2:?Test executable required}")
cd "$(dirname "$0")/.."
sha256sum --quiet -c docs/RELEASE.sha256 docs/PROVIDER.sha256
bash tools/check-elf.sh "$so"
"$contract" "$so"
