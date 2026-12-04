#include "../PSVshellPlus_Shell/hud_value.h"
#include <cassert>
#include <cstdio>

int main()
{
	psvs::HudValue targets;
	assert(targets.Take(0));
	assert(!targets.Take(0));
	assert(targets.Take(1));
	assert(!targets.Take(1));
	assert(targets.Take(-1));
	assert(!targets.Take(-1));
	assert(targets.Take(0));

	psvs::HudValue labels[5];
	int values[] = {0, 0, 30, 100, 96};
	int writes = 0;
	for (int frame = 0; frame < 600; ++frame)
		for (int i = 0; i < 5; ++i)
			writes += labels[i].Take(values[i]);
	assert(writes == 5);

	assert(labels[2].Take(31));
	assert(!labels[2].Take(31));
	assert(labels[2].Take(30));
	assert(!labels[0].Take(0));

	psvs::HudValue reopened;
	assert(reopened.Take(0));
	assert(!reopened.Take(0));
	std::puts("HUD: 5 label updates for 600 identical samples; changes and reopen passed");
}
