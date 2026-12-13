
## 2r-djd1 (claude-cloud-l3), 2026-12-13 11:22:00

# 0x140C1D290 (lane 2r-djd1)

Copy assignment of a record {u64 @0, bool @8, bool @9, optional<int> @0xC/0x10}. The control flow matches exactly,
including the uninitialized `[rsp]` read of the temporary's value on the empty path.

Blocker: register choice. The original keeps `this` in r8 (`mov r8, rcx`) and returns with `mov rax, r8` at each
exit; ours keeps `this` in rax once the 16-byte temporary forces the 0x18 frame (89 vs 103 bytes). Without the
padding there is no frame and it is 80 bytes with the same flow. Copy-ctor, union-storage and free-function
spellings didn't change it. Looks like regalloc, not source.
