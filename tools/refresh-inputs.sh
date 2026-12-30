#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
export LC_ALL=C
cd "$(dirname "$0")/.."
shopt -s nullglob
sha256sum Makefile SOURCE-MANIFEST.json docs/GUIDE.json docs/GUIDE.pdf > docs/RELEASE.sha256
sha256sum .github/workflows/*.yml VERSION exports.map src/* interface/infiltratr/*.h \
    i18n/* tests/* tools/* packaging/installer/* docs/ILLUSTRATION.svg* docs/GUIDE.svg* docs/render-guide.sh* \
    docs/reference/* > docs/PROVIDER.sha256
