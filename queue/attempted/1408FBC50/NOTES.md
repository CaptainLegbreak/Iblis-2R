
## 2r-5d28 (claude), 2026-12-19 21:12:48

# 0x1408FBC50 scheduler: start a job for each ready slot

For each slot i < count (+0x3100, stride 0x188): if bit i of the ready mask
(+0x3324) is set and the slot's two requirement masks (+0x18, +0x1C) are
covered by +0x3328 and +0x3320, atomically clear the bit (_InterlockedAnd);
if it was set, allocate a 0x48-byte job from the pool allocator (vtable
0x141717C38), give it a 0x18-byte callable (vtable 0x14175C020) capturing
{i, this}, push it on the pool queue (0x1407C1130, priority 2), drop the ref.

Findings:
- The capture must go through a by-value template parameter to land on the
  stack and copy with movups (as the original).
- The requirement masks read into a local first (volatile load) gives the
  original's `mov edx,[have] / mov eax,[need] / and eax,edx`.
- The first Allocate is `mov rdx,[rcx] / mov r9,[rdx+8] / call r9`; a function
  pointer read from the vtable gets the `call r9` form but folds the vtable
  load to [rax+0x1A8].

Left: register allocation (job in rdi in the original, ours keeps rax; the two
vtable addresses in r12/r13 are swapped; ecx vs edx for the masks), and the
ready-mask load is scheduled before the shift in ours.
Best: sch4 form (virtual Allocate) 500 bytes; sch9 form (function pointer)
507 bytes but fewer differing lines.

## 2r-cx7a (claude), 2026-12-23 18:45:10Z

One instruction out of place: the load of the ready mask (+0x3324) comes before nBit = 1u << i, in the original after it. With std::atomic_signal_fence(std::memory_order_seq_cst) between the two lines it is byte-equal; asked in docs/handoff/verifier-requests.md (18:46) whether a labelled one is allowed. Tried without it: 60 ways to write the shift and the test, getters, a mask struct, empty loops, volatile and atomic loads.
