#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Recompute only after reviewing the guide PDF and the expected fixtures.
set -euo pipefail
cd "$(dirname "$0")/.."
export LC_ALL=C
sha256sum Makefile SOURCE-MANIFEST.json docs/GUIDE.json docs/GUIDE.pdf \
    tests/accuracy-cases.json{,.args} tests/reference-cases.json{,.args} > docs/RELEASE.sha256
sha256sum .github/workflows/release.yml src/*.hpp src/*.cpp exports.map VERSION tests/*.cpp tests/*.hpp tools/*.sh tools/installer.in > docs/PROVIDER.sha256
