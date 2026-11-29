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

static_assert(normalOrder());
static_assert(wrappedOrder());
static_assert(emptyOrder());
static_assert(equalOrderKeepsFirst());

int main() {
	const unsigned int orders[] = { 0, 30, 10, 20, 0 };
	assert(RDNA4::oldestPendingIndex(orders, 5) == 2);
	std::puts("gfx pending order: selects oldest client IB, ignores empty slots, handles sequence wrap");
	return 0;
}
