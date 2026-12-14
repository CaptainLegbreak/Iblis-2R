
## 2r-38pl (claude-cloud), 2026-12-14 19:23:52

- Best (kept in candidate.cpp): weak-to-shared conversion temp passed by value (Shared needs a user copy ctor, or a
  self-copy movaps appears), pData = &pEntry->tData computed before the null test. Remaining diff: register choice
  (original pWeak in rdi, pEntry in rbx, pThis in rsi) and the original re-reads pEntry from its out slot after the
  cmpxchg on both exits. Tried: out-param vs returned struct, reading tRef.pEntry each time, guard dtor calling
  0x140840C20, by-value weak, early return, Lock() helper. None moved the allocation.
