#pragma once
#include <stdint.h>

enum { CHECK_RUNS = 5, CHECK_ITERATIONS = 16000000 };

static uint32_t cpu_work(uint32_t x, uint32_t iterations)
{
	for (uint32_t i = 0; i < iterations; ++i) {
		x ^= x << 13;
		x ^= x >> 17;
		x ^= x << 5;
		x += i;
	}
	return x;
}

static uint64_t median_us(const uint64_t samples[CHECK_RUNS])
{
	uint64_t sorted[CHECK_RUNS];
	for (int i = 0; i < CHECK_RUNS; ++i) {
		int j = i;
		for (; j > 0 && sorted[j - 1] > samples[i]; --j)
			sorted[j] = sorted[j - 1];
		sorted[j] = samples[i];
	}
	return sorted[CHECK_RUNS / 2];
}
