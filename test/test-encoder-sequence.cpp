#include "RDNA4EncoderSequence.h"

#include <cassert>
#include <cstdio>

int main() {
	enc::SequenceState sequence;

	// The first accepted picture must be an IDR.
	assert(sequence.shouldKey(false, 60));
	assert(sequence.pictureSinceKey(true) == 0);

	// Simulate a failed first encode: without commit, no GOP state changes.
	assert(sequence.frame == 0);
	assert(sequence.sinceKey == 0);
	assert(sequence.idrId == 0);
	assert(sequence.lastSlot == -1);
	assert(sequence.shouldKey(false, 60));

	sequence.commit(true, 0);
	assert(sequence.frame == 1);
	assert(sequence.sinceKey == 1);
	assert(sequence.idrId == 1);
	assert(sequence.lastSlot == 0);
	assert(!sequence.shouldKey(false, 60));

	// Commit one P picture, then the GOP interval requires another IDR.
	assert(sequence.pictureSinceKey(false) == 1);
	sequence.commit(false, 1);
	assert(sequence.frame == 2);
	assert(sequence.sinceKey == 2);
	assert(sequence.lastSlot == 1);
	assert(sequence.shouldKey(false, 2));
	assert(sequence.pictureSinceKey(true) == 0);

	// A failed scheduled IDR must leave the previous reference and counter intact.
	assert(sequence.frame == 2);
	assert(sequence.sinceKey == 2);
	assert(sequence.idrId == 1);
	assert(sequence.lastSlot == 1);
	assert(sequence.shouldKey(false, 2));

	sequence.commit(true, 0);
	assert(sequence.frame == 3);
	assert(sequence.sinceKey == 1);
	assert(sequence.idrId == 2);
	assert(sequence.lastSlot == 0);

	// Explicit key requests work independently of the scheduled interval.
	assert(sequence.shouldKey(true, 60));
	assert(sequence.pictureSinceKey(true) == 0);

	// A zero interval means only the initial IDR, not periodic IDRs.
	enc::SequenceState openGop;
	assert(openGop.shouldKey(false, 0));
	openGop.commit(true, 0);
	assert(!openGop.shouldKey(false, 0));
	openGop.commit(false, 1);
	assert(!openGop.shouldKey(false, 0));

	std::puts("encoder sequence: failed frames do not mutate GOP/reference state");
	return 0;
}
