#pragma once

namespace RDNA4 {

// SQ wave diagnostics must keep identical shader PCs from different VMIDs,
// micro-engines, and pipes separate. A PC is not an execution identity.
constexpr bool sameWaveGroup(unsigned long long leftPc, unsigned int leftVmid, unsigned int leftMe, unsigned int leftPipe,
                             unsigned long long rightPc, unsigned int rightVmid, unsigned int rightMe, unsigned int rightPipe) noexcept {
	return leftPc == rightPc && leftVmid == rightVmid && leftMe == rightMe && leftPipe == rightPipe;
}

// Count active shader waves by micro-engine and VMID independently of the
// bounded PC-group list. This summary remains useful when the detailed PC groups
// exceed the diagnostic table's fixed capacity.
constexpr bool addWaveMeVmidCount(unsigned int (&counts)[4][16], unsigned int me, unsigned int vmid) noexcept {
	if (me >= 4 || vmid >= 16 || counts[me][vmid] == ~0u)
		return false;
	++counts[me][vmid];
	return true;
}
} // namespace RDNA4
