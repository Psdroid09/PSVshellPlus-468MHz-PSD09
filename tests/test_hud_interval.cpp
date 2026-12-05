#include "../PSVshellPlus_Shell/hud_interval.h"
#include <cassert>
#include <cstdio>

using namespace psvs;

int main()
{
	HudInterval stats, dev;
	int nstats = 0, ndev = 0;
	for (uint32_t f = 0; f < 600; ++f) {
		uint32_t now = (f * 1000000u + 59u) / 60u;
		nstats += stats.Due(now, HudStatsPeriodUs);
		ndev += dev.Due(now, HudDevMonitorPeriodUs);
	}
	assert(nstats == 200);
	assert(ndev == 100);

	HudInterval wrap;
	assert(wrap.Due(UINT32_MAX - 10, 50));
	assert(!wrap.Due(0, 50));
	assert(!wrap.Due(38, 50));
	assert(wrap.Due(39, 50));
	assert(!wrap.Due(39, 50));
	assert(wrap.Due(1000, 50));
	assert(!wrap.Due(1001, 50));  // No catch-up bursts after pausing.
	HudInterval reopened;
	assert(reopened.Due(0, HudStatsPeriodUs));
	std::printf("HUD polling on 600 simulated ticks: %d stats, %d Dev intervals\n", nstats, ndev);
}
