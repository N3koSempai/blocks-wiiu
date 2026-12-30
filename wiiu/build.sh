#!/usr/bin/env bash
# Builds the self-contained app: wiiu/dist/blocks.wuhb
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
ROOT="$HERE/.."
LIB="${WIIU_SDL3_DIR:-$HOME/Documentos/Proyecto_WIIU}"
BUILD="$HERE/build"
DIST="$HERE/dist"

"$HERE/build_shaders.sh" "$BUILD/shaders"

# Everything the game reads goes inside the .wuhb
rm -rf "$BUILD/content" "$BUILD/blocks.wuhb"
mkdir -p "$BUILD/content" "$DIST"
cp "$BUILD"/shaders/*.gsh "$ROOT"/shaders/bin/*.json "$ROOT"/textures/*.png "$ROOT"/sounds/*.wav "$BUILD/content/"

"$LIB/tools/wiiu-cmake.sh" -S "$HERE" -B "$BUILD" -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_PREFIX_PATH="$LIB/workspace/portlib/stage/opt/devkitpro/portlibs/wiiu" \
  -DSDL3_DIR="$LIB/workspace/portlib/stage/opt/devkitpro/portlibs/wiiu/lib/cmake/SDL3"
"$LIB/tools/wiiu-cmake.sh" --build "$BUILD" -j"$(nproc)"

cp "$BUILD/blocks.wuhb" "$DIST/"
echo "OK: copy $DIST/blocks.wuhb to wiiu/apps/ on the SD card"
