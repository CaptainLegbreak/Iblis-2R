
## 2r-8hpw (claude), 2026-12-22 03:45:42Z

# 0x140C84010: run pending scheduler steps (at most once a second, five steps per call)

Manager = 0x140C84210(); SRW lock at manager+0x3ED0 (acquire/release around everything; the release is the tail
jump); the scheduler is the member at +0x68: last run time at +0, a chained hash map at +0x3CF0 (count +0x3D00),
task pointers at +0x3D10 indexed by the node's value at +8. Tasks: slot 1 IsPending, slot 2 Step.

best.cpp is the same size as the original and matches it except the time computation's registers:
- Writing the lock as a plain `void* pLock = &pManager->pLock; Acquire; Update(); Release;` (not a guard, and the
  scheduler body as an inline member) gives the original's rbp/rsi/rbx assignment.
- `Iterator it; it = Begin(); while (it.pNode)` (assignment, not initialisation) gives the original's iterator
  copies (Begin builds into a temporary that is copied to the loop variable).
- Left: in the inlined nanosecond clock the original keeps the frequency in rcx (result lands in rcx, then
  `mov rdx, rcx; sub rdx, [last]`); ours keeps it in r8. Tried the verified TIME_GetNanoseconds form, the sum in
  the other order, std::chrono durations, the 0x140C84CE0 form. The unused r14 save is reproduced.
