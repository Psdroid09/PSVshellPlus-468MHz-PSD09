#!/usr/bin/env python3
"""Compile the actual ARM hook against host mocks. This is NOT a Vita build."""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
source = (root / "PSVshellPlus_Kernel/main.c").read_text()
hook = source[source.index("int scePowerSetArmClockFrequency_patched("):source.index("int scePowerSetBusClockFrequency_patched(")]
menu = (root / "PSVshellPlus_Shell/impose.cpp").read_text()
table = re.search(r"k_cpuClock\[\]\s*=\s*\{([^}]+)\}", menu)
assert [int(n) for n in table.group(1).split(",")] == [41,83,111,166,222,333,444,468,500]
header = r"""
#include <assert.h>
#include <stddef.h>
typedef int SceInt32;
typedef int SceUID;
typedef int PsvsLockDevice;
#define SCE_OK 0
#define SCE_KERNEL_ERROR_INVALID_ARGUMENT -1
#define PSVS_CLOCK_MAGIC 0x4000
#define PSVS_LOCK_DEVICE_CPU 1
#define PSVS_500_MHZ_KEY 65536
#define PSVS_468_MHZ_KEY 131072
static int s_reqPid=1, s_injectId[]={0};
static int mask, standard, mul, divi, power_error, selector_error, lock_error, discard_lock;
static int psvsClockFrequencyIsLockedProc(int pid,int type) { (void)pid; return mask & type; }
static int psvsClockFrequencyUnlockProc(int pid,int type) { (void)pid; mask &= ~type; return 0; }
static int psvsClockFrequencyLockProc(int pid,int type) { (void)pid; if(lock_error) return -5; if(!discard_lock) mask |= type; return 0; }
static int set_standard(int freq) { if(power_error) return -2; standard=freq; mul=divi=0; return 0; }
static int set_selector(int m,int d) { if(selector_error) return -3; mul=m; divi=d; return 0; }
static int (*scePervasiveArmClockSelect)(int,int)=set_selector;
#define TAI_NEXT(fn,ref,freq) set_standard(freq)
"""
tail = r"""
static int set(int freq) { return scePowerSetArmClockFrequency_patched(freq+PSVS_CLOCK_MAGIC); }
int main(void) {
    assert(set(444)==0 && standard==444);
    assert(set(468)==0 && standard==444 && mul==9 && divi==15 && mask==PSVS_468_MHZ_KEY);
    assert(set(500)==0 && mul==15 && divi==16 && mask==PSVS_500_MHZ_KEY);
    assert(set(468)==0 && mask==PSVS_468_MHZ_KEY);
    assert(set(444)==0 && mask==0 && standard==444);
    mask=PSVS_LOCK_DEVICE_CPU;
    assert(scePowerSetArmClockFrequency_patched(333)==0 && standard==444);
    assert(set(468)==0 && mask==(PSVS_LOCK_DEVICE_CPU|PSVS_468_MHZ_KEY));
    assert(set(333)==0 && standard==333 && mask==PSVS_LOCK_DEVICE_CPU);
    mask=0;
    selector_error=1;
    assert(set(468)==-3 && standard==444 && mask==0);
    selector_error=0; lock_error=1;
    assert(set(468)==-5 && standard==444 && mul==0 && mask==0);
    lock_error=0; discard_lock=1;
    assert(set(468)==-1 && standard==444 && mul==0 && mask==0);
    discard_lock=0; power_error=1;
    assert(set(468)==-2 && mask==0);
    power_error=0; s_injectId[0]=-1;
    assert(set(468)==-1 && standard==444 && mask==0);
    s_injectId[0]=0; scePervasiveArmClockSelect=NULL;
    assert(set(468)==-1 && standard==444 && mask==0);
    scePervasiveArmClockSelect=set_selector;
    assert(set(500)==0 && mul==15 && divi==16 && mask==PSVS_500_MHZ_KEY);
    power_error=1;
    assert(set(468)==-2 && mul==15 && divi==16 && mask==PSVS_500_MHZ_KEY);
    assert(set(333)==-2 && mul==15 && mask==PSVS_500_MHZ_KEY);
    power_error=0; s_injectId[0]=-1;
    assert(set(468)==-1 && mul==15 && divi==16 && mask==PSVS_500_MHZ_KEY);
    s_injectId[0]=0;
    assert(set(468)==0 && mul==9 && divi==15 && mask==PSVS_468_MHZ_KEY);
    power_error=1;
    assert(set(500)==-2 && mul==9 && divi==15 && mask==PSVS_468_MHZ_KEY);
    assert(set(222)==-2 && mul==9 && mask==PSVS_468_MHZ_KEY);
    power_error=0; selector_error=1;
    assert(set(500)==-3 && standard==444 && mul==0 && mask==0);
    return 0;
}
"""
with tempfile.TemporaryDirectory() as tmp:
    c = Path(tmp) / "clock_test.c"
    exe = Path(tmp) / "clock_test"
    c.write_text(header + hook + tail)
    subprocess.run(["cc","-std=c99","-Wall","-Wextra","-Werror",str(c),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print("PASS: host clock hook, menu table, transitions and mocked failures")
