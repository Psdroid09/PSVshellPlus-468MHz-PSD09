#!/usr/bin/env python3
"""Exercise the actual FPS hook with mocked display/continuation calls."""
from pathlib import Path
import subprocess
import tempfile

src = (Path(__file__).resolve().parents[1] / "PSVshellPlus_Kernel/main.c").read_text()
hook = src[src.index("int sceDisplaySetFrameBufInternal_patched("):
           src.index("int scePowerSetArmClockFrequency_patched(")]
header = r"""
#include <assert.h>
#include <stddef.h>
typedef int SceInt32;
typedef int SceDisplayHead;
typedef int SceDisplayFrameBufType;
typedef struct { const void *base; } SceDisplayFrameBuf;
static int s_fpsCounterTarget=-1, heads, counts, forwards;
static int sceDisplayGetPrimaryHead(void) { ++heads; return 0; }
static void psvsCalcFps(void) { ++counts; }
static int next(int head, int type, const SceDisplayFrameBuf *fb, int timing) {
    ++forwards;
    assert(timing == 37);
    return head*10 + type + !!fb;
}
#define TAI_NEXT(fn, ref, head, type, fb, timing) next(head,type,fb,timing)
"""
tail = r"""
int main(void) {
    int pixel;
    SceDisplayFrameBuf empty = {NULL}, valid = {&pixel};
    for (int i=0;i<1000;++i)
        assert(sceDisplaySetFrameBufInternal_patched(0,1,&valid,37)==2);
    assert(!heads && !counts && forwards==1000);
    s_fpsCounterTarget=1;
    assert(sceDisplaySetFrameBufInternal_patched(0,2,&valid,37)==3);
    assert(sceDisplaySetFrameBufInternal_patched(0,1,NULL,37)==1);
    assert(sceDisplaySetFrameBufInternal_patched(0,1,&empty,37)==2);
    assert(!heads && !counts);
    assert(sceDisplaySetFrameBufInternal_patched(1,1,&valid,37)==12);
    assert(heads==1 && !counts);
    assert(sceDisplaySetFrameBufInternal_patched(0,1,&valid,37)==2);
    assert(heads==2 && counts==1 && forwards==1005);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    c = Path(tmp) / "display.c"
    exe = c.with_suffix("")
    c.write_text(header + hook + tail)
    subprocess.run(["cc", "-std=c99", "-Wextra", "-Wall", "-Werror", str(c),
                    "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
print("PASS: disabled HUD avoids display queries; eligible frames count and all frames forward")
