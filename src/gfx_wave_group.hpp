#pragma once

namespace RDNA4 {

// SQ wave diagnostics must keep identical shader PCs from different VMIDs
// separate. A PC is not a process identity: two clients can run the same code.
constexpr bool sameWaveGroup(unsigned long long leftPc, unsigned int leftVmid,
                             unsigned long long rightPc, unsigned int rightVmid) noexcept {
	return leftPc == rightPc && leftVmid == rightVmid;
}

} // namespace RDNA4
