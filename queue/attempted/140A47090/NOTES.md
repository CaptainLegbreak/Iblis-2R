
## 2r-8hy5 (claude), 2026-12-14 15:44:24

# 140A47090 wait until done == total (SRW lock + condition variable)

Source is right apart from registers: ours keeps `this` in rbx and saves rdi/rsi; the original keeps
it in rdi and saves rbx/rsi (16 bytes differ, all register encodings). Reads must be non-volatile to get
`cmp [rcx+0x510], eax`. The unnamed import at the wait call takes (cond 0x550, lock 0x548, INFINITE, 0),
which fits SleepConditionVariableSRW. Register allocation.
