#include "gfx_pending.hpp"

#include <cassert>
#include <cstdio>

constexpr bool normalOrder() {
	constexpr unsigned int orders[] = { 0, 30, 10, 20, 0 };
	return RDNA4::oldestPendingIndex(orders, 5) == 2;
}

constexpr bool wrappedOrder() {
	// 0xfffffffc was submitted first, then 0xfffffffe, then 1 after zero was skipped.
	constexpr unsigned int orders[] = { 1, 0xfffffffeu, 0xfffffffcu };
	return RDNA4::oldestPendingIndex(orders, 3) == 2;
}

constexpr bool emptyOrder() {
	constexpr unsigned int orders[] = { 0, 0, 0 };
	return RDNA4::oldestPendingIndex(orders, 3) == -1 &&
	       RDNA4::oldestPendingIndex(orders, 0) == -1;
}

constexpr bool equalOrderKeepsFirst() {
	constexpr unsigned int orders[] = { 0, 7, 7 };
	return RDNA4::oldestPendingIndex(orders, 3) == 1;
}

constexpr bool resetSafetyPolicy() {
	return RDNA4::gfxVmidResetSafe(0, false, false, false) &&
	       RDNA4::gfxVmidResetSafe(1, false, false, false) &&
	       !RDNA4::gfxVmidResetSafe(2, false, false, false) &&
	       !RDNA4::gfxVmidResetSafe(0, true, false, false) &&
	       !RDNA4::gfxVmidResetSafe(0, false, true, false) &&
	       !RDNA4::gfxVmidResetSafe(1, false, false, true);
}

constexpr bool resetCandidatePolicy() {
	return RDNA4::gfxResetCandidateVmid(0, 8, 10, true, true) == 10 &&
	       RDNA4::gfxResetCandidateVmid(1, 8, 10, true, true) == 10 &&
	       RDNA4::gfxResetCandidateVmid(0, 8, 0, false, true) == 8 &&
	       RDNA4::gfxResetCandidateVmid(2, 8, 10, true, true) == 0 &&
	       RDNA4::gfxResetCandidateVmid(0, 8, 10, true, false) == 0 &&
	       RDNA4::gfxResetCandidateVmid(0, 8, 0, true, true) == 0 &&
	       RDNA4::gfxResetCandidateVmid(0, 0, 16, true, true) == 0 &&
	       RDNA4::gfxResetCandidateVmid(0, 16, 0, false, true) == 0;
}

static_assert(normalOrder());
static_assert(wrappedOrder());
static_assert(emptyOrder());
static_assert(equalOrderKeepsFirst());
static_assert(resetSafetyPolicy());
static_assert(resetCandidatePolicy());

int main() {
	const unsigned int orders[] = { 0, 30, 10, 20, 0 };
	assert(RDNA4::oldestPendingIndex(orders, 5) == 2);
	assert(RDNA4::gfxResetCandidateVmid(2, 8, 10, true, true) == 0);
	assert(RDNA4::gfxResetCandidateVmid(0, 8, 10, true, false) == 0);
	std::puts("gfx pending order: head selection, sequence wrap, and pooled-VMID reset policy pass");
	return 0;
}
