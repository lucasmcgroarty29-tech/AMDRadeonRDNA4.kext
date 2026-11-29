#include "gfx_wave_group.hpp"

#include <cassert>
#include <cstdio>

constexpr bool countsMeVmidsIndependently() {
	unsigned int counts[4][16] {};
	return RDNA4::addWaveMeVmidCount(counts, 0, 8) &&
	       RDNA4::addWaveMeVmidCount(counts, 0, 10) &&
	       RDNA4::addWaveMeVmidCount(counts, 1, 8) &&
	       RDNA4::addWaveMeVmidCount(counts, 0, 8) &&
	       counts[0][8] == 2 && counts[0][10] == 1 && counts[1][8] == 1 &&
	       counts[1][10] == 0 && counts[2][8] == 0;
}

constexpr bool rejectsInvalidAndSaturatedMeVmids() {
	unsigned int counts[4][16] {};
	counts[2][3] = ~0u;
	return !RDNA4::addWaveMeVmidCount(counts, 4, 3) &&
	       !RDNA4::addWaveMeVmidCount(counts, 2, 16) &&
	       !RDNA4::addWaveMeVmidCount(counts, 2, 3) &&
	       counts[2][3] == ~0u;
}

static_assert(countsMeVmidsIndependently());
static_assert(rejectsInvalidAndSaturatedMeVmids());

int main() {
	constexpr unsigned long long kShaderPc = 0x0000000107ed0098ull;
	static_assert(RDNA4::sameWaveGroup(kShaderPc, 8, 0, 0, kShaderPc, 8, 0, 0));
	static_assert(!RDNA4::sameWaveGroup(kShaderPc, 8, 0, 0, kShaderPc, 8, 1, 0));
	static_assert(!RDNA4::sameWaveGroup(kShaderPc, 8, 0, 0, kShaderPc, 8, 0, 1));
	static_assert(!RDNA4::sameWaveGroup(kShaderPc, 8, 0, 0, kShaderPc, 10, 0, 0));
	static_assert(!RDNA4::sameWaveGroup(kShaderPc, 8, 0, 0, kShaderPc + 4, 8, 0, 0));

	assert(RDNA4::sameWaveGroup(kShaderPc, 8, 0, 0, kShaderPc, 8, 0, 0));
	assert(!RDNA4::sameWaveGroup(kShaderPc, 8, 0, 0, kShaderPc, 8, 0, 1));
	unsigned int counts[4][16] {};
	assert(RDNA4::addWaveMeVmidCount(counts, 0, 8));
	assert(RDNA4::addWaveMeVmidCount(counts, 0, 10));
	assert(RDNA4::addWaveMeVmidCount(counts, 1, 8));
	assert(RDNA4::addWaveMeVmidCount(counts, 0, 8));
	assert(counts[0][8] == 2 && counts[0][10] == 1 && counts[1][8] == 1);
	assert(!RDNA4::addWaveMeVmidCount(counts, 4, 8));
	assert(!RDNA4::addWaveMeVmidCount(counts, 0, 16));
	std::puts("gfx wave grouping: PC/VMID/ME/pipe groups and ME/VMID summaries pass");
	return 0;
}
