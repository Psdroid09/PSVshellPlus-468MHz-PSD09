#!/usr/bin/env bash
# Produces a matching PSVshellPlus development pair; not a hardware certification.
set -euo pipefail
: "${VITASDK:?Set VITASDK to the unpacked open VitaSDK}"
: "${TAIHEN_SDK:?Set TAIHEN_SDK to the unpacked taiHEN SDK}"
: "${PAF_COMPONENT:?Set PAF_COMPONENT to the vitasdk-paf-component checkout}"
: "${PAF_REPO:?Set PAF_REPO to the ScePaf-RE checkout}"
here="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
root="$(CDPATH= cd -- "$here/../.." && pwd)"
export VITASDK="$(realpath "$VITASDK")" TAIHEN_SDK="$(realpath "$TAIHEN_SDK")"
export PATH="$VITASDK/bin:$PATH"
comp="$(realpath "$PAF_COMPONENT")"
repo="$(realpath "$PAF_REPO")"
component_rev=9a68b07aa2d7247a756765bf154f292cda20aed3
paf_rev=b76d6ae00516b107d37e7e8a1a16211e3b729a07
out="${1:?Provide a new output directory}"
mkdir -- "$out"
out="$(realpath "$out")"
work="$out/work"
mkdir -- "$work" "$work/ScePaf-RE" "$work/component" "$work/paf" "$work/kernel-stubs" "$out/dist"
git -C "$repo" archive "$paf_rev" | tar -xf - -C "$work/ScePaf-RE"
git -C "$comp" archive "$component_rev" | tar -xf - -C "$work/component"
patch --batch -p2 -d "$work/ScePaf-RE" < "$work/component/vitasdk_2.patch" > "$work/paf-patch.log"
cp "$work/component/include/map" "$work/ScePaf-RE/include/paf/std/map"
cp "$work/component/include/math.h" "$work/ScePaf-RE/include/paf/math/math.h"
python3 - "$work/ScePaf-RE/include/paf/math/math.h" <<'PY'
from pathlib import Path
from sys import argv
p = Path(argv[1])
code = p.read_text()
old = "\t\t\tv4(float a, float b"
if code.count(old) != 1:
    raise SystemExit("Unexpected public PAF v4 layout")
p.write_text(code.replace(old, """\t\t\tvoid set_x(float value) { impl.a = value; }
\t\t\tvoid set_y(float value) { impl.b = value; }
\t\t\texplicit v4(float value) : v4(value, value, value, value) {}

""" + old))
PY
gsrc="$work/component/libpaf/emd2yml/src"
cc -O2 -c "$gsrc/sha1.c" -o "$work/paf/sha1.o"
c++ -std=c++11 -O2 -fno-rtti -fno-exceptions -fshort-wchar "$gsrc/main.cpp" "$work/paf/sha1.o" -o "$work/paf/emd2yml"
(
  cd "$work/paf"
  ./emd2yml > ScePaf.yml
  grep -q 'ScePafWidget:' ScePaf.yml
  vita-libs-gen-2 -yml=./ScePaf.yml -output=./ -cmake=false
  make -s -j"${JOBS:-8}"
)
bash "$here/build-kernel.sh" "$work/kernel"
vita-elf-export k "$work/kernel/kernel.elf" "$here/kernel-exports.yml" "$work/kernel-stubs/exports.yml"
vita-libs-gen "$work/kernel-stubs/exports.yml" "$work/kernel-stubs/gen"
make -s -C "$work/kernel-stubs/gen" -j"${JOBS:-8}"
arch=(-mthumb -march=armv7-a -mfpu=neon -mfloat-abi=hard)
compile=("${arch[@]}" -DNDEBUG -O2 -fshort-wchar -Werror=write-strings
    -I"$here/shell-include" -I"$work/ScePaf-RE/include" -I"$TAIHEN_SDK/include")
src="$root/PSVshellPlus_Shell"
arm-vita-eabi-gcc "${compile[@]}" -std=gnu11 -c "$src/psvs.c" -o "$work/psvs.o"
objects=("$work/psvs.o")
for f in "$src"/{hud,impose,main,profile,tracker,utils}.cpp "$here/vitasdk-runtime.cpp"; do
  obj="$work/$(basename "$f").o"
  arm-vita-eabi-g++ "${compile[@]}" -std=gnu++11 -include limits -fno-exceptions -fno-rtti \
    '-D__declspec(x)=' -c "$f" -o "$obj"
  objects+=("$obj")
done
arm-vita-eabi-g++ "${arch[@]}" -Wl,-q,-e,__module_start -nostdlib -o "$work/shell.elf" \
  "${objects[@]}" -L"$work/paf" -L"$work/kernel-stubs/gen" -L"$TAIHEN_SDK/lib" \
  -lScePaf_stub_weak -lPSVshellPlus_Kernel_stub -ltaihen_stub -lSceLibKernel_stub \
  -lSceKernelThreadMgr_stub -lSceProcessmgr_stub -lSceIofilemgr_stub -lSceAppMgr_stub \
  -lSceVshBridge_stub -lScePower_stub -lSceDisplay_stub -lSceCodecEngineWrapper_stub -lgcc
test -z "$(arm-vita-eabi-nm -u "$work/shell.elf")"
vita-elf-create -e "$here/shell-exports.yml" "$work/shell.elf" "$work/shell.velf"
vita-make-fself -c "$work/shell.velf" "$out/dist/PSVshellPlus_Shell.suprx"
cp "$work/kernel/PSVshellPlus_Kernel.skprx" "$src/psvshell_plugin.rco" "$out/dist/"
python3 "$here/verify-pair.py" "$out/dist"
(cd "$out/dist"; sha256sum PSVshellPlus_Kernel.skprx PSVshellPlus_Shell.suprx psvshell_plugin.rco > SHA256SUMS.txt)
printf 'Development pair (no hardware test): %s\n' "$out/dist"
