#!/usr/bin/env bash
# Builds blocks.wuhb and the SD card folder: wiiu/dist/wiiu/apps/blocks/
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$HERE/.."
LIB="${WIIU_SDL3_DIR:-$HOME/Documentos/Proyecto_WIIU}"
BUILD="$HERE/build"
DIST="$HERE/dist/wiiu/apps/blocks"

"$HERE/build_shaders.sh" "$BUILD/shaders"
"$LIB/tools/wiiu-cmake.sh" -S "$HERE" -B "$BUILD" -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_PREFIX_PATH="$LIB/workspace/portlib/stage/opt/devkitpro/portlibs/wiiu" \
  -DSDL3_DIR="$LIB/workspace/portlib/stage/opt/devkitpro/portlibs/wiiu/lib/cmake/SDL3"
"$LIB/tools/wiiu-cmake.sh" --build "$BUILD" -j"$(nproc)"

mkdir -p "$DIST"
cp "$BUILD/blocks.wuhb" "$BUILD"/shaders/*.gsh "$ROOT"/shaders/bin/*.json "$ROOT"/textures/*.png "$ROOT"/sounds/*.wav "$DIST/"
echo "OK: copy $HERE/dist/wiiu to the root of the SD card"
