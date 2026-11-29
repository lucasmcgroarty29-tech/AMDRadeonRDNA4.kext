#pragma once

namespace RDNA4 {

static_assert(sizeof(unsigned int) == 4, "gfx submission order requires a 32-bit unsigned int");

// Compare non-zero 32-bit submission orders modulo wrap. The gfx ring can have at
// most 128 unretired entries, so the active window is far below half the sequence space.
constexpr bool gfxOrderBefore(unsigned int candidate, unsigned int current) noexcept {
	return candidate && current && candidate != current &&
	       static_cast<unsigned int>(current - candidate) < 0x80000000u;
}

// A fixed-VMID reset is safe only when the target has no outstanding compute IBs,
// the compute runtime is not globally wedged, and its shared compute queue is up and not wedged.
// vmShared=2 uses per-job VMIDs and is always excluded below.
constexpr bool gfxVmidResetSafe(unsigned int vmShared, bool runtimeWedged,
                                bool computeOutstanding, bool sharedQueueUnavailable) noexcept {
	return vmShared != 2 && !runtimeWedged && !computeOutstanding && !sharedQueueUnavailable;
}

// A pooled client can acquire a different VMID for each job, so its current c.vmid
// does not identify an older queued IB. In that mode, return 0 to disable speculative
// reset and preserve the conservative wedge path. Also return 0 whenever the target's
// compute queue state is not known to be idle.
constexpr unsigned int gfxResetCandidateVmid(unsigned int vmShared, unsigned int waitingVmid,
                                             unsigned int oldestVmid, bool hasOldest, bool safe) noexcept {
	if (vmShared == 2 || !safe)
		return 0;
	const unsigned int candidate = hasOldest ? oldestVmid : waitingVmid;
	return candidate >= 1 && candidate <= 15 ? candidate : 0;
}

// Return the client slot with the oldest non-zero per-client head order, or -1
// when no client has pending work. Equal orders keep the first slot.
constexpr int oldestPendingIndex(const unsigned int *orders, unsigned int count) noexcept {
	unsigned int oldest = count;
	for (unsigned int i = 0; i < count; i++) {
		if (!orders[i])
			continue;
		if (oldest == count || gfxOrderBefore(orders[i], orders[oldest]))
			oldest = i;
	}
	return oldest == count ? -1 : static_cast<int>(oldest);
}

} // namespace RDNA4
