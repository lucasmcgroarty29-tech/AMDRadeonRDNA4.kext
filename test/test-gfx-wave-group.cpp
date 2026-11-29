#include "gfx_wave_group.hpp"

#include <cassert>
#include <cstdio>

constexpr bool countsVmidsIndependently() {
	unsigned int counts[16] {};
	return RDNA4::addWaveVmidCount(counts, 8) &&
	       RDNA4::addWaveVmidCount(counts, 10) &&
	       RDNA4::addWaveVmidCount(counts, 8) &&
	       counts[8] == 2 && counts[10] == 1 && counts[9] == 0;
}

constexpr bool rejectsInvalidAndSaturatedVmids() {
	unsigned int counts[16] {};
	counts[3] = ~0u;
	return !RDNA4::addWaveVmidCount(counts, 16) &&
	       !RDNA4::addWaveVmidCount(counts, 3) &&
	       counts[3] == ~0u;
}

static_assert(countsVmidsIndependently());
static_assert(rejectsInvalidAndSaturatedVmids());

int main() {
	constexpr unsigned long long kShaderPc = 0x0000000107ed0098ull;
	static_assert(RDNA4::sameWaveGroup(kShaderPc, 8, kShaderPc, 8));
	static_assert(!RDNA4::sameWaveGroup(kShaderPc, 8, kShaderPc, 10));
	static_assert(!RDNA4::sameWaveGroup(kShaderPc, 0, kShaderPc, 8));
	static_assert(!RDNA4::sameWaveGroup(kShaderPc, 8, kShaderPc + 4, 8));

	assert(RDNA4::sameWaveGroup(kShaderPc, 8, kShaderPc, 8));
	assert(!RDNA4::sameWaveGroup(kShaderPc, 8, kShaderPc, 4));
	unsigned int counts[16] {};
	assert(RDNA4::addWaveVmidCount(counts, 8));
	assert(RDNA4::addWaveVmidCount(counts, 10));
	assert(RDNA4::addWaveVmidCount(counts, 8));
	assert(counts[8] == 2 && counts[10] == 1 && counts[9] == 0);
	assert(!RDNA4::addWaveVmidCount(counts, 16));
	std::puts("gfx wave grouping: PC/VMID groups and VMID summaries are independent");
	return 0;
}
