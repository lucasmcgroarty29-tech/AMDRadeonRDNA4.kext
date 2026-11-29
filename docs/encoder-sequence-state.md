# Encoder GOP state regression

The encoder's GOP/reference counters must describe the last successfully encoded picture, not the picture currently being attempted. A failed keyframe must not reset the POC/frame-number sequence or discard the previous successful reference.

The implementation computes the candidate picture's GOP index without mutating committed state. It calls `SequenceState::commit()` only after the Vulkan encode succeeds and the access unit has been assembled.

Run the hardware-independent state test from the repository root:

```sh
sh test/test-encoder-sequence.sh
```

This test covers initial IDR selection, P-picture progression, scheduled and forced IDRs, a failed first frame, a failed scheduled IDR, and a zero keyframe interval. It does not replace a real VCN/Vulkan hardware test; that still needs an RDNA4 card and the matching macOS driver environment.
