#!/usr/bin/env bash
set -euo pipefail
: "${VITASDK:?Set VITASDK to the unpacked open VitaSDK}"
export PATH="$VITASDK/bin:$PATH"
here="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
samples="$VITASDK/share/gcc-arm-vita-eabi/samples/common"
out="${1:?Provide a new output directory}"
mkdir -- "$out"
arm-vita-eabi-gcc -O2 -std=gnu11 -Wextra -Wall -Werror -I"$samples" -c "$here/main.c" -o "$out/main.o"
arm-vita-eabi-gcc -O2 -std=gnu11 -c "$samples/debugScreen.c" -o "$out/debugScreen.o"
arm-vita-eabi-gcc -Wl,-q -o "$out/check.elf" "$out/main.o" "$out/debugScreen.o" \
  -lSceDisplay_stub -lSceCtrl_stub -lSceSysmem_stub \
  -lSceLibKernel_stub -lSceKernelThreadMgr_stub -lSceProcessmgr_stub
vita-elf-create "$out/check.elf" "$out/check.velf"
vita-make-fself -s -c "$out/check.velf" "$out/eboot.bin"
vita-mksfoex -s TITLE_ID=PSDC04680 -s APP_VER=01.00 "Prueba CPU PSD09" "$out/param.sfo"
vita-pack-vpk -s "$out/param.sfo" -b "$out/eboot.bin" "$out/PSVitaCheck-PSD09.vpk"
