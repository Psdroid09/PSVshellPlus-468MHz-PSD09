#pragma once
#include <stdint.h>

namespace psvs
{
	// Let the menu attach immediately during normal transitions. When no
	// view appears, keep looking without walking the widget tree every frame.
	class MenuProbe
	{
	public:
		constexpr MenuProbe() : started(false), slow(false), first(0), last(0) {}

		void Reset() { started = false; slow = false; }

		bool Due(uint32_t now)
		{
			if (!started) {
				first = now;
				started = true;
			} else {
				if (!slow && now - first >= 500000u)
					slow = true;
				if (slow && now - last < 100000u)
					return false;
			}
			last = now;
			return true;
		}

	private:
		bool started;
		bool slow;
		uint32_t first;
		uint32_t last;
	};
}
