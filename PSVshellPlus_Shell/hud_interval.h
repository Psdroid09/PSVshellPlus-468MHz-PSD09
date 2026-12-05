#pragma once
#include <stdint.h>

namespace psvs
{
	enum { HudStatsPeriodUs = 50000, HudDevMonitorPeriodUs = 100000 };

	class HudInterval
	{
	public:
		HudInterval() : last(0), started(false) {}

		bool Due(uint32_t now, uint32_t minimum)
		{
			if (started && now - last < minimum)
				return false;
			last = now;
			started = true;
			return true;
		}

	private:
		uint32_t last;
		bool started;
	};
}
