#include <psp2/ctrl.h>
#include <psp2/kernel/cpu.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/processmgr.h>
#include <inttypes.h>
#include "debugScreen.h"
#include "workload.h"

struct Measurement {
	uint64_t us;
	int cpu;
	int rc;
};

static const int labels[] = {444, 468, 500};
static struct Measurement results[3];
static struct Measurement current;
static volatile uint32_t checksum;
static int selected;
static int probe_cpu = -1, probe_rc, probe_done;

static int measure(SceSize argc, void *argv)
{
	(void)argc; (void)argv;
	uint64_t samples[CHECK_RUNS];
	current.cpu = sceKernelGetCpuId();
	if (current.cpu != 0)
		return -1;

	checksum = cpu_work((uint32_t)sceKernelGetProcessTimeWide(), CHECK_ITERATIONS / 8);
	for (int i = 0; i < CHECK_RUNS; ++i) {
		uint32_t seed = (uint32_t)sceKernelGetProcessTimeWide() ^ (uint32_t)(i + 1);
		uint64_t start = sceKernelGetProcessTimeWide();
		checksum = cpu_work(seed, CHECK_ITERATIONS);
		samples[i] = sceKernelGetProcessTimeWide() - start;
		if (!samples[i] || sceKernelGetCpuId() != 0)
			return -2;
	}
	current.us = median_us(samples);
	return 0;
}

static int probe(SceSize argc, void *argv)
{
	(void)argc; (void)argv;
	probe_cpu = sceKernelGetCpuId();
	return 0;
}

static int run_worker(SceKernelThreadEntry entry, int affinity)
{
	SceUID thread = sceKernelCreateThread("psd09_check", entry, 0x10000100,
	                                    0x4000, 0, affinity, NULL);
	if (thread < 0)
		return thread;
	int result = sceKernelStartThread(thread, 0, NULL);
	if (result >= 0) {
		int status;
		result = sceKernelWaitThreadEnd(thread, &status, NULL);
		if (result < 0) {
			// The owner process exits rather than leaking a possibly running worker.
			sceKernelExitProcess(result);
			return result;
		}
		result = status;
	}
	int deleted = sceKernelDeleteThread(thread);
	return result < 0 ? result : deleted;
}

static void draw(int busy)
{
	psvDebugScreenSetCoordsXY(0, 0);
	psvDebugScreenPrintf("\e[2JPSVShellPlus PSD09 | Prueba de CPU y CapUnlocker\n\n"
		"1. Abre el menu PS y cambia solo CPU. Deja GPU/BUS/XBAR iguales.\n"
		"2. Cierra el menu. Con IZQ/DER elige la etiqueta que pusiste.\n"
		"3. X mide rendimiento. TRIANGULO comprueba el cuarto nucleo.\n"
		"   START sale. La app no cambia frecuencias ni carga plugins.\n\n");
	for (int i = 0; i < 3; ++i) {
		psvDebugScreenPrintf("%c %d MHz (etiqueta): ", selected == i ? '>' : ' ', labels[i]);
		if (results[i].rc < 0)
			psvDebugScreenPrintf("sin medicion (0x%08" PRIX32 ")\n", (uint32_t)results[i].rc);
		else if (results[i].us)
			psvDebugScreenPrintf("%" PRIu64 ".%03" PRIu64 " ms (mediana de 5)\n",
				results[i].us / 1000, results[i].us % 1000);
		else
			psvDebugScreenPrintf("pendiente\n");
	}
	if (probe_done) {
		if (probe_rc < 0)
			psvDebugScreenPrintf("\nCuarto nucleo: solicitud fallida (0x%08" PRIX32 ").\n", (uint32_t)probe_rc);
		else
			psvDebugScreenPrintf("\nCuarto nucleo: ejecutado en CPU %d (esperado: 3).\n", probe_cpu);
	}
	if (busy)
		psvDebugScreenPrintf("\nMidiendo. No abras el menu hasta que termine.\n");
}

int main(void)
{
	if (psvDebugScreenInit() < 0)
		return 1;
	SceCtrlData pad;
	unsigned previous = 0;
	draw(0);

	for (;;) {
		if (sceCtrlPeekBufferPositive(0, &pad, 1) > 0) {
			unsigned pressed = pad.buttons & ~previous;
			previous = pad.buttons;
			if (pressed & SCE_CTRL_START)
				break;
			if ((pressed & SCE_CTRL_LEFT) && selected > 0) {
				--selected;
				draw(0);
			} else if ((pressed & SCE_CTRL_RIGHT) && selected < 2) {
				++selected;
				draw(0);
			} else if (pressed & SCE_CTRL_CROSS) {
				draw(1);
				sceKernelDelayThread(150000);
				current = (struct Measurement){0, -1, 0};
				current.rc = run_worker(measure, SCE_KERNEL_CPU_MASK_USER_0);
				results[selected] = current;
				draw(0);
			} else if (pressed & SCE_CTRL_TRIANGLE) {
				probe_cpu = -1;
				probe_rc = run_worker(probe, SCE_KERNEL_CPU_MASK_SYSTEM);
				probe_done = 1;
				draw(0);
			}
		}
		sceKernelDelayThread(20000);
	}
	psvDebugScreenFinish();
	return 0;
}
