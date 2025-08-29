#!/usr/bin/env bash

set -euo pipefail

COMPDB="compile_commands.json"

if [[ ! -f "$MESON_SOURCE_ROOT/$COMPDB" ]]; then
    ln -s "$MESON_BUILD_ROOT/$COMPDB" "$MESON_SOURCE_ROOT/$COMPDB"
fi
