#!/usr/bin/env bash
# Builds the Wii U .gsh shaders from the prebuilt SPIR-V in shaders/bin.
# WIIU_SDL3_DIR: checkout of wiiu-sdl3-gx2 with the CafeGLSL 'wiiu' fork already built.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
LIB="${WIIU_SDL3_DIR:-$HOME/Documentos/Proyecto_WIIU}"
OUT="${1:-$ROOT/wiiu/build/shaders}"
BIN="$ROOT/shaders/bin"
export GLSLCOMPILER="${GLSLCOMPILER:-$LIB/workspace/cafeglsl-wiiu/repo/build-host/cafecompiler/glslcompiler}"
SC="${SPIRVCROSS:-$(command -v spirv-cross || echo "$HOME/.local/opt/spirv-cross/usr/bin/spirv-cross")}"
mkdir -p "$OUT"

for n in sky raycast ui; do
  "$LIB/tools/wiiu-shaderc" -q -vs "$BIN/$n.vert.spv" -fs "$BIN/$n.frag.spv" -o "$OUT/$n.gsh"
done

# These two read an int3 from a storage buffer, which CafeGLSL rejects: split it into three ints.
TMP="$(mktemp -d)"; trap 'rm -rf "$TMP"' EXIT
for n in opaque transparent; do
  "$SC" "$BIN/$n.vert.spv" --version 430 --no-es --no-support-nonzero-baseinstance --flip-vert-y --fixup-clipspace --output "$TMP/v.glsl"
  "$SC" "$BIN/$n.frag.spv" --version 430 --no-es --no-support-nonzero-baseinstance --output "$TMP/f.glsl"
  sed -i -e 's/ivec3 Position;/int px; int py; int pz;/' \
         -e 's/vec3(lightBuffer\._m0\[\([A-Za-z0-9_]*\)\]\.Position)/vec3(float(lightBuffer._m0[\1].px), float(lightBuffer._m0[\1].py), float(lightBuffer._m0[\1].pz))/g' "$TMP/f.glsl"
  if grep -q '\.Position\b' "$TMP/f.glsl"; then echo "error: unpatched vector read in $n" >&2; exit 1; fi
  "$GLSLCOMPILER" --uniform-mode block -vs "$TMP/v.glsl" -ps "$TMP/f.glsl" -o "$OUT/$n.gsh" >/dev/null
  [ -s "$OUT/$n.gsh" ]
done
