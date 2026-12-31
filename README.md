# Blocks for Wii U

[**Blocks**](https://github.com/jsoulier/blocks), a voxel sandbox game written in C and HLSL by [jsoulier](https://github.com/jsoulier), running on Wii U as a native homebrew application.

It is ported with **SDL3** and its `SDL_gpu` API, using the GX2 backend from [wiiu-sdl3-gx2](https://github.com/N3koSempai/wiiu-sdl3-gx2). The game does not call GX2 directly.

All credit for the game goes to the original author. The original README is kept in [README.upstream.md](README.upstream.md). This port is based on upstream commit `64d3f22`.

## Status

- Runs on Wii U (Aroma) at around 30 FPS.
- On-screen counter with FPS, frame time and render resolution (the resolution follows the console's TV setting).
- Current limitation: world saving is not functional, so changes to the world are lost on exit.

## Performance with torches

The frame rate drops when several torches are placed. This comes from how the game computes lighting: for every pixel, the fragment shader loops over all the lights in the surrounding 3x3 chunks. The design is the same as upstream, and its cost is more noticeable on the Wii U.

## Changes made for the Wii U

- Precompiled `.gsh` shaders.
- No MSAA, `RGBA16F` position buffer, 1280x720 window.
- Big-endian fix for light colours.
- A shader storage buffer `int3` split into three `int`, because the shader compiler rejects vector reads there.
- `SDL_TLS` instead of `_Thread_local`.
- Asset and save paths for the SD card, and small POSIX stubs for SQLite.

Wii U build files are in [`wiiu/`](wiiu).

## Building

Build on Linux. You need:

- [devkitPro](https://devkitpro.org) with devkitPPC and wut.
- A checkout of [wiiu-sdl3-gx2](https://github.com/N3koSempai/wiiu-sdl3-gx2) with the static library and the CafeGLSL compiler built. In that checkout:

  ```bash
  tools/fetch-externals.sh
  tools/build-sdl.sh
  tools/build-portlib.sh
  tools/build-cafeglsl-wiiu.sh
  ```

- `spirv-cross`.

Then, in this repository:

```bash
WIIU_SDL3_DIR=/path/to/wiiu-sdl3-gx2 ./wiiu/build.sh
```

## Installing

Download `blocks.wuhb` from the [Releases](https://github.com/N3koSempai/blocks-wiiu/releases) page (or build it: it is created at `wiiu/dist/blocks.wuhb`), copy it to `sd:/wiiu/apps/` and start it from the Aroma menu. It is self-contained: no other files are needed.

A log is written to `sd:/blocks_log.txt`.

## Controls (GamePad)

| Input | Action |
|---|---|
| Left stick / Right stick | Move / Look |
| B | Jump, or fly up |
| A | Fly down |
| X | Toggle flying |
| ZR / ZL | Break / Place block |
| L / R | Change block |
| Right stick click | Pick block |
| Left stick click | Sprint |
| Y | Reset time of day |

## License

The original game is released into the public domain ([Unlicense](LICENSE.txt)), and so are the changes in this port.

Third-party code keeps its own license: [jsmn](lib/jsmn/jsmn.h) (MIT), [stb](lib/stb) and [SQLite](lib/sqlite3) (see their headers), SDL3 and wiiu-sdl3-gx2 (zlib).

Unofficial homebrew, for testing only.
