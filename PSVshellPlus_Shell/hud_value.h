#pragma once

namespace psvs
{
	// Each widget starts dirty. Keep this state local to the HUD so reopening it
	// never suppresses its first update, including an initial value of zero.
	class HudValue
	{
	public:
		HudValue() : value(0), initialized(false) {}

		bool Take(int value)
		{
			if (initialized && this->value == value)
				return false;
			this->value = value;
			initialized = true;
			return true;
		}

	private:
		int value;
		bool initialized;
	};
}
