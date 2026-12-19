
## 2r-pty9 (claude), 2026-12-19 23:02:14

Locked pointer set removal: SRW lock, murmur3 fmix64 bucket, chained nodes {next, shared ref}, frees node via
allocator slot 4, returns 1/0; the shared-reference parameter is taken by value and released at the end.
Best: same length (354), 12 bytes differ: only the result and the parameter's control pointer swap registers
(ours result in edi and control in rbx, original the reverse).
Needed to get this far: control block vtable {S0, S1, Destroy, Delete} with std::atomic<int> counts at 8/0xC;
release written `strong.fetch_sub(1) == 1` then `weak.fetch_sub(1) - 1 == 0` (as in matched 1402C31D0);
erase as an inline helper with an explicit if/else for found/not found; empty-table test in the caller.
Tried without change: node free through a helper, empty-table test inside the helper, early returns (worse),
inverting the found test (worse).
