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

constexpr bool totalsAcrossMicroEngines() {
	unsigned int counts[4][16] {};
	return RDNA4::addWaveMeVmidCount(counts, 0, 8) &&
	       RDNA4::addWaveMeVmidCount(counts, 1, 8) &&
	       RDNA4::addWaveMeVmidCount(counts, 3, 10) &&
	       RDNA4::waveVmidTotal(counts, 8) == 2 &&
	       RDNA4::waveVmidTotal(counts, 10) == 1 &&
	       RDNA4::waveVmidTotal(counts, 9) == 0 &&
	       RDNA4::waveVmidTotal(counts, 16) == 0;
}

constexpr bool saturatesVmidTotals() {
	unsigned int counts[4][16] {};
	counts[0][8] = ~0u - 1;
	counts[1][8] = 10;
	return RDNA4::waveVmidTotal(counts, 8) == ~0u;
}

static_assert(countsMeVmidsIndependently());
static_assert(rejectsInvalidAndSaturatedMeVmids());
static_assert(totalsAcrossMicroEngines());
static_assert(saturatesVmidTotals());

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
	assert(RDNA4::waveVmidTotal(counts, 8) == 3);
	assert(RDNA4::waveVmidTotal(counts, 10) == 1);
	assert(RDNA4::waveVmidTotal(counts, 9) == 0);
	assert(RDNA4::waveVmidTotal(counts, 16) == 0);

	// Modes 0/1 bind a VMID to a client; mode 2 follows the current PASID LUT.
	static_assert(RDNA4::waveClientMatches(false, true, 8, 0, 8, 0));
	static_assert(!RDNA4::waveClientMatches(false, true, 8, 0, 9, 0));
	static_assert(RDNA4::waveClientMatches(true, true, 0, 19, 12, 19));
	static_assert(!RDNA4::waveClientMatches(true, true, 12, 19, 12, 20));
	static_assert(!RDNA4::waveClientMatches(true, true, 12, 0, 12, 0));
	static_assert(!RDNA4::waveClientMatches(false, false, 8, 0, 8, 0));
	static_assert(!RDNA4::waveClientMatches(false, true, 8, 0, 0, 0));
	static_assert(RDNA4::nextWaveGroupSamples(false, 2) == 1);
	static_assert(RDNA4::nextWaveGroupSamples(true, 0) == 1);
	static_assert(RDNA4::nextWaveGroupSamples(true, 1) == 2);
	static_assert(RDNA4::nextWaveGroupSamples(true, 2) == 3);
	static_assert(RDNA4::nextWaveGroupSamples(true, ~0u) == ~0u);
	std::puts("gfx wave grouping: PC/VMID/ME/pipe groups and per-VMID totals pass");
	return 0;
}
