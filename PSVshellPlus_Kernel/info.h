#pragma once

#include <kernel.h>
#include <scetypes.h>

#include "common.h"

extern int(*sceKernelGetPhyMemPartInfoCore)(SceKernelPhyMemPart *pPhyMemPart, ScePhyMemPartInfoCore *pInfo);

extern int(*sceSysconGetBatteryCurrent)(SceInt32 *res);

SceVoid psvsCalcFps();