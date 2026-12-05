#!/bin/sh
set -eu
# BearSSL's portable source is bundled with the ESP8266 Arduino framework.
root=$(cd "$(dirname "$0")/.." && pwd)
bear=${1:-"$HOME/.platformio/packages/framework-arduinoespressif8266/tools/sdk/ssl/bearssl"}
wire="$root/src/wire"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
cc -D_POSIX_C_SOURCE=200809L -std=c11 -O2 -I"$wire" -I"$bear/inc" -I"$bear/src" -c "$wire"/*.c \
    "$bear/src/symcipher/aes_ct.c" "$bear/src/symcipher/aes_ct_ctr.c" "$bear/src/symcipher/aes_ct_enc.c" \
    "$bear/src/aead/gcm.c" "$bear/src/hash/ghash_ctmul32.c" "$bear/src/codec/"*.c
ar rcs wire.a ./*.o
for name in crypto identity provision_query topic time; do
    cc -D_POSIX_C_SOURCE=200809L -std=c11 -O2 -I"$wire" "$root/tests/test_$name.c" wire.a -lm -o test
    ./test
done
c++ -std=c++14 -I"$root/src" "$root/tests/test_mobile.cpp" "$root/src/AirNginWire.cpp" wire.a -o test
./test
echo "Mobile profile, addressed command and telemetry fixtures passed."
