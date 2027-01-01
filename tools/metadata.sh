#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Parse literal build metadata without executing the Makefile.
repository=$(sed -n 's/^PROVIDER_REPOSITORY := //p' Makefile)
name=$(sed -n 's/^RESOURCE_NAME := //p' Makefile)
[[ $repository =~ ^(Clock|Calendar)-[A-Za-z0-9-]+$ && $name =~ ^[A-Za-z0-9][A-Za-z0-9\ -]*$ ]] || exit 1
id=${repository#*-}
id=${id,,}

# File and guide share a stem. Keep the full display name for the module ABI.
installed_name='Early Edo Japanese Temporal'
