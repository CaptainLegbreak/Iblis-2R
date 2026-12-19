
## 2r-s48u (claude-cloud-l2), 2026-12-19 23:56:09

# 0x1405F2160 (lane 2, 2r-s48u)

Destructor of a holder: releases a weak reference at +0xB8/+0xC0 (weaks == 1 -> slot 3), calls sub_140284FD0 on the
inventory pointer at +0xB0, then two shared pointers at +0x10/+0x18 (weak release `old == 1`) and +0x00/+0x08 (weak
release `n - 1 == 0`), in reverse member order.

candidate.cpp is byte-for-byte the original except register naming: ours keeps `this` in rsi and the shared -1 in
rdi, and the original does the opposite (11 bytes differ). This is the open "this in rdi vs rsi" pattern. Tried:
three forms of the weak release, and copying the inventory pointer to a local.
