#!/usr/bin/env bash
# Development build only; does not build or package the shell plugin.
set -euo pipefail
: "${VITASDK:?Set VITASDK to the open VitaSDK installation}"
: "${TAIHEN_SDK:?Set TAIHEN_SDK to the unpacked taiHEN SDK release}"
here="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
root="$(CDPATH= cd -- "$here/../.." && pwd)"
export PATH="$VITASDK/bin:$PATH"
out="${1:-$root/build-vitasdk-kernel}"
mkdir -p -- "$out"
out="$(CDPATH= cd -- "$out" && pwd)"
cc=arm-vita-eabi-gcc
arch=(-mthumb -march=armv7-a -mfpu=neon)
objects=()
for name in clock info main; do
  "$cc" "${arch[@]}" -std=gnu11 -O2 -fno-builtin -Werror=overflow \
    -I"$here/include" -I"$TAIHEN_SDK/include" \
    -c "$root/PSVshellPlus_Kernel/$name.c" -o "$out/$name.o"
  objects+=("$out/$name.o")
done
"$cc" "${arch[@]}" -Wl,-q,-e,__module_start -nostdlib -o "$out/kernel.elf" \
  "${objects[@]}" -L"$TAIHEN_SDK/lib" -ltaihenForKernel_stub -ltaihenModuleUtils_stub \
  -lSceDisplayForDriver_stub -lSceSysmemForDriver_stub -lSceProcessmgrForDriver_stub \
  -lScePowerForDriver_stub -lSceSysrootForKernel_stub -lSceSysclibForDriver_stub -lgcc
test -z "$(arm-vita-eabi-nm -u "$out/kernel.elf")"
vita-elf-create -e "$here/kernel-exports.yml" "$out/kernel.elf" "$out/kernel.velf"
vita-make-fself -c "$out/kernel.velf" "$out/PSVshellPlus_Kernel.skprx"
printf 'Built development kernel only (not tested on Vita): %s\n' "$out/PSVshellPlus_Kernel.skprx"
