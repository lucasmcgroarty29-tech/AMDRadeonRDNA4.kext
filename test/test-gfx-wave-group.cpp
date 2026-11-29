#include "gfx_wave_group.hpp"

#include <cassert>
#include <cstdio>

int main() {
	using RDNA4::sameWaveGroup;

	constexpr unsigned long long kShaderPc = 0x0000000107ed0098ull;
	static_assert(sameWaveGroup(kShaderPc, 8, kShaderPc, 8));
	static_assert(!sameWaveGroup(kShaderPc, 8, kShaderPc, 10));
	static_assert(!sameWaveGroup(kShaderPc, 0, kShaderPc, 8));
	static_assert(!sameWaveGroup(kShaderPc, 8, kShaderPc + 4, 8));

	assert(sameWaveGroup(kShaderPc, 8, kShaderPc, 8));
	assert(!sameWaveGroup(kShaderPc, 8, kShaderPc, 4));
	std::puts("gfx wave grouping: identical PCs remain separated by VMID");
	return 0;
}
