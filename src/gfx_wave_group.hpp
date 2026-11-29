#pragma once

namespace RDNA4 {

// SQ wave diagnostics must keep identical shader PCs from different VMIDs
// separate. A PC is not a process identity: two clients can run the same code.
constexpr bool sameWaveGroup(unsigned long long leftPc, unsigned int leftVmid,
                             unsigned long long rightPc, unsigned int rightVmid) noexcept {
	return leftPc == rightPc && leftVmid == rightVmid;
}

// Count active shader waves by VMID independently of the bounded PC-group list.
// The summary remains useful even when more distinct PC/VMID groups exist than
// the detailed diagnostic table can retain.
constexpr bool addWaveVmidCount(unsigned int (&counts)[16], unsigned int vmid) noexcept {
	if (vmid >= 16 || counts[vmid] == ~0u)
		return false;
	++counts[vmid];
	return true;
}

} // namespace RDNA4
