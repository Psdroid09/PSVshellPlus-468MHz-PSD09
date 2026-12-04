#pragma once
#define PSVS_VITASDK 1
#include <vitasdkkern.h>
#include <psp2kern/kernel/sysroot.h>
#include <psp2kern/kernel/cpu/atomic.h>
#include <psp2kern/kernel/sysmem/data_transfers.h>
#include <arm_acle.h>
#include <psp2/kernel/error.h>
#define __builtin_mrc(c, op, n, m, o) __arm_mrc(c, op, n, m, o)
#define __builtin_mcr(c, op, n, m, o, v) __arm_mcr(c, op, v, n, m, o)
#define sceKernelRegisterKPLS ksceKernelCreateProcessLocalStorage
#define sceKernelGetRemoteKPLS(p,k,o,c) ksceKernelGetProcessLocalStorageAddrForPid(p,k,(void **)(o),c)
#define sceKernelCopyToUser ksceKernelCopyToUser
#define sceKernelStrncpyFromUser ksceKernelStrncpyFromUser
#define sceKernelGetProcessTimeLow ksceKernelGetProcessTimeLowCore
#define sceKernelSysrootGetCurrentAddressSpaceCB() ((uintptr_t)ksceKernelSysrootGetCurrentAddressSpaceCB())
#define sceDisplayGetPrimaryHead ksceDisplayGetPrimaryHead
#define scePowerSetArmClockFrequency kscePowerSetArmClockFrequency
#define scePowerSetBusClockFrequency kscePowerSetBusClockFrequency
#define scePowerSetGpuClockFrequencyInternal kscePowerSetGpuClockFrequencyInternal
#define scePowerSetGpuXbarClockFrequency kscePowerSetGpuXbarClockFrequency
#define scePowerGetArmClockFrequencyProc kscePowerGetArmClockFrequencyProc
#define scePowerGetGpuClockFrequencyProc kscePowerGetGpuClockFrequencyProc
#define scePowerGetGpuXbarClockFrequencyProc kscePowerGetGpuXbarClockFrequencyProc
#define scePowerGetBusClockFrequencyProc kscePowerGetBusClockFrequencyProc
#define scePowerGetArmClockFrequency kscePowerGetArmClockFrequency
#define scePowerGetGpuClockFrequencyInternal kscePowerGetGpuClockFrequencyInternal
#define scePowerGetBusClockFrequency kscePowerGetBusClockFrequency
#define scePowerGetGpuXbarClockFrequency kscePowerGetGpuXbarClockFrequency
#define TAI_NEXT(fn, ref, ...) TAI_CONTINUE(int, ref, __VA_ARGS__)
#define sceAtomicLoad32AcqRel(addr) __atomic_load_n((addr), __ATOMIC_ACQUIRE)
#define sceAtomicStore32AcqRel(addr, val) __atomic_store_n((addr), (val), __ATOMIC_RELEASE)
int module_get_offset(SceUID pid, SceUID modid, int segidx, size_t offset, uintptr_t *addr);
int module_get_export_func(SceUID pid, const char *modname, uint32_t libnid, uint32_t funcnid, uintptr_t *func);
