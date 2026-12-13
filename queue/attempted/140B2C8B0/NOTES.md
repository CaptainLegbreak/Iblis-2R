
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 12:55:59

# 0x140B2C8B0 (lane 4)
Recursive-aware thread lock: owner = GetCurrentThreadId()+1 via CAS64 at +0; returns null if this thread already owns it,
else spins (1000 tries, then Sleep(0) and +100000) with pause, and returns the lock.
Best: best.cpp (120 vs 116). Two differences: our build rotates the spin loop (second CAS at the bottom) where the original keeps
one CAS at the loop top with `pause; jmp top`; and the original saves rsi at entry+0x18 (home-slot pattern) where ours uses entry+0x10.
Tried: while form (sl1), for(;;) with break (sl2), inline TryLock helper (sl3), explicit continue (sl4): all 120.
