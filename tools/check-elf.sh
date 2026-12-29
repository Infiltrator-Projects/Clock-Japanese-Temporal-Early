#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
export LC_ALL=C
module=$1
fail() { printf 'Clock binary failed qualification. %s\n' "$*" >&2; exit 1; }
dynamic=$(readelf --wide --dynamic "$module")
[[ $dynamic == *"Dynamic section"* && $dynamic != *"(NEEDED)"* ]] || fail "Unexpected dependency"
[[ $dynamic != *"(INIT"* && $dynamic != *"(FINI"* ]] || fail "Unexpected startup or shutdown code"
imports=$(nm -D --undefined-only "$module")
[[ -z $imports ]] || fail "External imports $imports"
exports=$(nm -D --defined-only "$module" | awk '$2 != "A" {print $2, $3}' | sort)
expected='T infiltratr_temporal_clock_provider_v1@@CLOCK_RESOURCE_1
T infiltratr_temporal_resource_metadata_v1@@CLOCK_RESOURCE_1'
[[ $exports == "$expected" ]] || fail "Wrong ABI exports $exports"
echo 'ELF passed, two versioned exports, zero imported symbols, zero shared dependencies'
