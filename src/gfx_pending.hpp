#pragma once

namespace RDNA4 {

// Compare non-zero 32-bit submission orders modulo wrap. The gfx ring can have at
// most 128 unretired entries, so the active window is far below half the sequence space.
constexpr bool gfxOrderBefore(unsigned int candidate, unsigned int current) noexcept {
	return candidate && current && candidate != current &&
	       static_cast<unsigned int>(current - candidate) < 0x80000000u;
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
