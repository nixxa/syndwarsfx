# 32-bit build of syndwarsfx. The binary only links for i386.
# C is built PIC so it can link OpenAL (protected symbols reject non-PIC
# copy relocations). The executable is non-PIE: the checked-in assembly
# uses absolute addresses. -mincoming-stack-boundary=2 tells GCC that
# assembly callers only keep 4-byte alignment, so each C function realigns
# the stack before calling SDL. Without that, libX11 faults on movaps.
# SDL comes from Debian bookworm; Ubuntu 20.04's SDL2 is too old for the
# controller code in this tree.
# Build: podman build --platform linux/386 -t syndwarsfx:laptop .
FROM --platform=linux/386 docker.io/library/debian:bookworm

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential \
        autoconf \
        automake \
        pkg-config \
        python3 \
        python3-polib \
        libsdl2-dev \
        libopenal-dev \
        libvorbis-dev \
        libogg-dev \
        libpng-dev \
        zlib1g-dev \
        libwildmidi-dev \
        patchelf \
        ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY . .

# Libraries this laptop does not ship as 32-bit packages are copied beside
# the binary. The launcher sets LD_LIBRARY_PATH to that directory.
RUN autoreconf -if \
    && mkdir build && cd build \
    && CFLAGS='-O2 -fPIC -fno-PIE -mincoming-stack-boundary=2' \
       CXXFLAGS='-O2 -fPIC -fno-PIE -mincoming-stack-boundary=2' \
       CCASFLAGS='-fno-PIE' \
       LDFLAGS='-fno-PIE -no-pie -Wl,--disable-new-dtags -Wl,-rpath,$ORIGIN/lib' \
       ../configure \
           --prefix=/home/nixxa/games \
           --with-data-path=/home/nixxa/games/syndwarsfx \
           --disable-lb-wscreen-control \
    && make -j"$(nproc)" \
    && make install \
    && bash /src/docker/bundle-libs.sh
