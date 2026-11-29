#include "gfx_wave_group.hpp"

#include <cassert>
#include <cstdio>

int main() {
	using RDNA4::sameWaveGroup;
	using RDNA4::addWaveVmidCount;

	constexpr unsigned long long kShaderPc = 0x0000000107ed0098ull;
	constexpr bool countsVmidsIndependently() {
		unsigned int counts[16] {};
		return addWaveVmidCount(counts, 8) &&
		       addWaveVmidCount(counts, 10) &&
		       addWaveVmidCount(counts, 8) &&
		       counts[8] == 2 && counts[10] == 1 && counts[9] == 0;
	}
	static_assert(countsVmidsIndependently());
	constexpr bool rejectsInvalidAndSaturatedVmids() {
		unsigned int counts[16] {};
		counts[3] = ~0u;
		return !addWaveVmidCount(counts, 16) &&
		       !addWaveVmidCount(counts, 3) &&
		       counts[3] == ~0u;
	}
	static_assert(rejectsInvalidAndSaturatedVmids());
	static_assert(sameWaveGroup(kShaderPc, 8, kShaderPc, 8));
	static_assert(!sameWaveGroup(kShaderPc, 8, kShaderPc, 10));
	static_assert(!sameWaveGroup(kShaderPc, 0, kShaderPc, 8));
	static_assert(!sameWaveGroup(kShaderPc, 8, kShaderPc + 4, 8));

	assert(sameWaveGroup(kShaderPc, 8, kShaderPc, 8));
	assert(!sameWaveGroup(kShaderPc, 8, kShaderPc, 4));
	unsigned int counts[16] {};
	assert(addWaveVmidCount(counts, 8));
	assert(addWaveVmidCount(counts, 10));
	assert(addWaveVmidCount(counts, 8));
	assert(counts[8] == 2 && counts[10] == 1 && counts[9] == 0);
	assert(!addWaveVmidCount(counts, 16));
	std::puts("gfx wave grouping: PC/VMID groups and VMID summaries are independent");
	return 0;
}
