#pragma once

#include <cstdint>

namespace enc {

// GOP/reference state is committed only after the hardware accepted a picture.
// Keeping the proposed picture's GOP index separate prevents a failed IDR from
// resetting the sequence state of the last successfully encoded reference.
struct SequenceState {
	uint32_t frame = 0;
	uint32_t sinceKey = 0;
	uint32_t idrId = 0;
	int32_t lastSlot = -1;

	constexpr bool shouldKey(bool forceKey, uint32_t keyInterval) const noexcept {
		return forceKey || lastSlot < 0 || (keyInterval && sinceKey >= keyInterval);
	}

	constexpr uint32_t pictureSinceKey(bool key) const noexcept {
		return key ? 0 : sinceKey;
	}

	void commit(bool key, int32_t slot) noexcept {
		if (key) {
			++idrId;
			sinceKey = 1;
		} else {
			++sinceKey;
		}
		lastSlot = slot;
		++frame;
	}
};

} // namespace enc
