#pragma once

namespace RDNA4 {

// SQ wave diagnostics must keep identical shader PCs from different VMIDs
// separate. A PC is not a process identity: two clients can run the same code.
constexpr bool sameWaveGroup(unsigned long long leftPc, unsigned int leftVmid, unsigned int leftMe, unsigned int leftPipe,
                             unsigned long long rightPc, unsigned int rightVmid, unsigned int rightMe, unsigned int rightPipe) noexcept {
	return leftPc == rightPc && leftVmid == rightVmid && leftMe == rightMe && leftPipe == rightPipe;
}

// Count active shader waves by VMID independently of the bounded PC-group list.
// The summary remains useful even when more distinct PC/VMID groups exist than
// the detailed diagnostic table can retain.
constexpr bool addWaveMeVmidCount(unsigned int (&counts)[4][16], unsigned int me, unsigned int vmid) noexcept {
	if (me >= 4 || vmid >= 16 || counts[me][vmid] == ~0u)
		return false;
	++counts[me][vmid];
	return true;
}
} // namespace RDNA4
