# Project Build & Runtime Environment

Whenever building the `syndwarsfx` image or game binaries, use the following facts:

- **Game data folder**: `~/games/syndwarsfx`
- **Game binaries folder**: `~/games/syndwarsfx`
- **Build method**: Use `podman` and the root `Dockerfile` (`podman build --platform linux/386 -t syndwarsfx:laptop .`) to build the game binaries.
- **Deploy safely (preserve custom libs)**: Copy `/home/nixxa/games/syndwarsfx/syndwarsfx.bin` (and updated `conf/` or `language/` files if changed) from the built image into `~/games/syndwarsfx`. **Never overwrite** `~/games/syndwarsfx/lib/libSDL2-2.0.so.0` or `~/games/syndwarsfx/lib/libxkbcommon.so.0` (these are custom 32-bit builds from `~/games/swfx-deps`).
