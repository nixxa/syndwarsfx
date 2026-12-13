---
name: build-syndwarsfx
description: >-
  Builds the 32-bit syndwarsfx binary using podman and the root Dockerfile,
  extracts the built binary into ~/games/syndwarsfx while preserving custom
  host-built SDL2 and libxkbcommon libraries, and verifies the deployment.
  Use this skill whenever asked to build, rebuild, or install syndwarsfx.
---

# Build and Deploy SyndWarsFX

## Steps

1. **Build the 32-bit image** from the repository root using `podman` and the root `Dockerfile` (note: `podman` requires running outside the sandbox to access container storage):

   ```bash
   podman build --platform linux/386 -t syndwarsfx:laptop .
   ```

2. **Extract the built binary safely** from `/home/nixxa/games/syndwarsfx` inside the image without overwriting `~/games/syndwarsfx/lib/` (which holds custom host-built `libSDL2-2.0.so.0` and `libxkbcommon.so.0` from `~/games/swfx-deps`):

   ```bash
   cid=$(podman create syndwarsfx:laptop)
   podman cp "$cid:/home/nixxa/games/syndwarsfx/syndwarsfx.bin" ~/games/syndwarsfx/syndwarsfx.bin
   # Only if conf/ or language/ changed in this build:
   # podman cp "$cid:/home/nixxa/games/syndwarsfx/conf/." ~/games/syndwarsfx/conf/
   # podman cp "$cid:/home/nixxa/games/syndwarsfx/language/." ~/games/syndwarsfx/language/
   podman rm "$cid"
   ```

   - Do **not** overwrite `~/games/syndwarsfx/lib/libSDL2-2.0.so.0` or `~/games/syndwarsfx/lib/libxkbcommon.so.0`.
   - Only copy a new `.so` from the container's `/home/nixxa/games/syndwarsfx/lib/` if `readelf -d ~/games/syndwarsfx/syndwarsfx.bin` shows a newly added `NEEDED` dependency that is missing from `~/games/syndwarsfx/lib/`.
   - The `syndwarsfx` container only builds text files under `language/` (`guitext.dat`, `alltext-*.wad/.idx`); sprite packs (`icons*.{dat,tab}`, etc.) are built separately from `syndwarsfx-gfx`. Do not overwrite `syndwarsfx-gfx` sprite packs in `~/games/syndwarsfx/language/` when deploying a binary build.

3. **Verify the deployment**:

   ```bash
   readelf -h ~/games/syndwarsfx/syndwarsfx.bin | awk '/Class|Machine|Type/'
   readelf -d ~/games/syndwarsfx/syndwarsfx.bin | awk '/RPATH|RUNPATH|NEEDED/'
   sha256sum \
     ~/games/swfx-deps/prefix/sdl/lib/libSDL2-2.0.so.0.3200.10 \
     ~/games/syndwarsfx/lib/libSDL2-2.0.so.0 \
     ~/games/swfx-deps/prefix/lib/libxkbcommon.so.0.8.1 \
     ~/games/syndwarsfx/lib/libxkbcommon.so.0
   ```

   Confirm `syndwarsfx.bin` is `ELF32` / `Intel 80386` / `EXEC` with `RPATH: [$ORIGIN/lib]`, and that both custom library SHA-256 digests match `~/games/swfx-deps/prefix/`.

## Custom Host Dependencies Reference

If `libSDL2-2.0.so.0` or `libxkbcommon.so.0` ever need to be rebuilt for the host, their sources and build configs live under `~/games/swfx-deps/`:
- `~/games/swfx-deps/src/SDL2-2.32.10` (built in `~/games/swfx-deps/src/sdl-build`, installed to `~/games/swfx-deps/prefix/sdl/lib/`)
- `~/games/swfx-deps/src/libxkbcommon-xkbcommon-1.8.1` (built with Meson cross file `~/games/swfx-deps/i386.ini`, installed to `~/games/swfx-deps/prefix/lib/`)
