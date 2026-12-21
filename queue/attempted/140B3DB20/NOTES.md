
## 2r-8hy5 (claude), 2026-12-21 01:19:36

# 140B3DB20 notes (2r-8hy5)
Shared acquire on a reader/writer word at +0x38 (0 free, -n = n readers, tid+1 = writer) returning a guard
{object ref (xadd +1 at +8 when non-null), lock ptr or null when the writer is this thread}. Spin: 1000 tries,
then Sleep(0) and +100000, pause between CAS(0 -> -1) tries. candidate.cpp is 3 bytes off: the original
zero-extends the thread id in place (`mov eax,eax; inc rax; cmp rdi,rax`) where ours uses ecx/rcx.
Needed: the decrement retry as an inner do/while (gives the loop-head alignment) and _InterlockedExchangeAdd(+1)
for the ref (not _InterlockedIncrement). Tried casts, operand order, an owner local, inline owner helpers, an
inverted test. Register choice only.
