#include "../PSVshellPlus_Shell/menu_probe.h"
#include <cassert>
#include <cstdio>

int main()
{
	psvs::MenuProbe steady;
	int attempts = 0;
	for (uint32_t f = 0; f < 600; ++f)
		attempts += steady.Due((f * 1000000u + 59u) / 60u);
	assert(attempts == 125);
	assert(steady.Due(600000000u)); // Long waits do not silently disable the menu.
	assert(!steady.Due(600000001u));
	steady.Reset();
	assert(steady.Due(600000001u)); // Reopen starts at full speed.
	assert(steady.Due(600000002u));

	psvs::MenuProbe wrap;
	uint32_t start = UINT32_MAX - 20000u;
	assert(wrap.Due(start));
	assert(wrap.Due(start + 499999u));
	assert(!wrap.Due(start + 500000u));
	assert(wrap.Due(start + 599999u));
	std::printf("Menu waiting for a view: %d widget lookups in 600 simulated ticks\n", attempts);
}
