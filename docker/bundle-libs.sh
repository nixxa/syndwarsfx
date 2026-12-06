#!/bin/bash
# Copy shared libraries the i386 binary needs into <prefix>/lib, except glibc
# and the host GPU stack. Those come from this laptop's lib32 packages.
set -euo pipefail

root=/home/nixxa/games/syndwarsfx
mkdir -p "$root/lib"

if [[ ! -f $root/syndwarsfx.bin ]]; then
    mv "$root/syndwarsfx" "$root/syndwarsfx.bin"
fi

queue=("$root/syndwarsfx.bin")
while ((${#queue[@]})); do
    obj=${queue[0]}
    queue=("${queue[@]:1}")
    while read -r lib; do
        [[ -f $lib ]] || continue
        base=$(basename "$lib")
        case $base in
            libc.so.*|libm.so.*|libdl.so.*|libpthread.so.*|librt.so.*|libresolv.so.*|libutil.so.*|libnsl.so.*|ld-linux.so.*|libnss_*|libGL.so*|libGLX.so*|libGLdispatch.so*|libEGL.so*|libvulkan.so*|libdrm.so*|libgbm.so*|libglapi.so*)
                continue
                ;;
        esac
        dest=$root/lib/$base
        if [[ ! -e $dest ]]; then
            cp -L "$lib" "$dest"
            queue+=("$dest")
        fi
    done < <(ldd "$obj" | awk '/=> \// {print $3}')
done

# $ORIGIN in a Makefile recipe is eaten by the shell ($O + RIGIN). Set the
# run path here instead. Private plugins such as libpulsecommon sit beside
# the library that loads them.
patchelf --set-rpath '$ORIGIN/lib' --force-rpath "$root/syndwarsfx.bin"
for lib in "$root"/lib/*.so*; do
    patchelf --set-rpath '$ORIGIN' --force-rpath "$lib"
done

cat > "$root/syndwarsfx" << 'EOF'
#!/bin/sh
here=$(CDPATH= cd -- "$(dirname "$0")" && pwd)
export LD_LIBRARY_PATH="$here/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "$here/syndwarsfx.bin" "$@"
EOF
chmod 755 "$root/syndwarsfx" "$root/syndwarsfx.bin"

echo "---- binary ----"
readelf -h "$root/syndwarsfx.bin" | awk '/Class|Machine|Type/'
echo "---- rpath ----"
readelf -d "$root/syndwarsfx.bin" | awk '/RPATH|RUNPATH|NEEDED/'
echo "---- bundled ----"
ls -1 "$root/lib"
