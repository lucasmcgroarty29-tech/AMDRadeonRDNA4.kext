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
// Sum the per-ME counts for one VMID. Saturation keeps the helper well-defined
// even for synthetic test inputs; the hardware wave count is far below this bound.
constexpr unsigned int waveVmidTotal(const unsigned int (&counts)[4][16], unsigned int vmid) noexcept {
	if (vmid >= 16)
		return 0;
	unsigned int total = 0;
	for (unsigned int me = 0; me < 4; me++) {
		if (counts[me][vmid] > ~0u - total)
			return ~0u;
		total += counts[me][vmid];
	}
	return total;
}

// Fixed-VMID modes identify a client by its lifetime VMID. The pooled mode
// identifies it by the current IH PASID mapping, because a VMID can be rebound.
constexpr bool waveClientMatches(bool usePasid, bool active,
                                 unsigned int clientVmid, unsigned int clientPasid,
                                 unsigned int waveVmid, unsigned int wavePasid) noexcept {
	if (!active || !waveVmid)
		return false;
	return usePasid ? (wavePasid != 0 && clientPasid == wavePasid) : (clientVmid == waveVmid);
}

// The scan observes groups, not individual wave identities. Count consecutive
// samples in which the same PC/VMID/ME/pipe group is present.
constexpr unsigned int nextWaveGroupSamples(bool matchedPrevious, unsigned int previousSamples) noexcept {
	if (!matchedPrevious || !previousSamples)
		return 1;
	return previousSamples == ~0u ? ~0u : previousSamples + 1;
}

} // namespace RDNA4
