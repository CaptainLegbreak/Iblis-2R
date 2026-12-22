
## 2r-7a4c (claude), 2026-12-22 09:18:10Z

# 140B1E590 check the window rect, then under a shared object's lock copy a global rect to the target; state = 4

Shape (best.cpp): rect at 0x15C != rect at 0x218 -> 140BD36B0(0x85100083, this+0x1C, <dropped>, 0) (match.py strips the dropped r8 itself; pass nullptr). If g_141DEB0B0 != 2: shared = 140B1C070(this->p130) (refcount at +0x20, released with xadd -1 == 0 -> 140B1DBD0), lock at shared+0x10 (the original computes &shared->lock even when null, giving rsi = 0x10), copy g_141E53890 (4 ints) to p170+0x24.
Left: the original saves rbx/rsi up front with a 0x40 frame, loads all four ints before storing (copy through a temporary), keeps one merged path (no tail duplication) and has a `nop` after the 140B1DBD0 call, which suggests guard objects living on the stack. Tried: guard + ref classes, a Rect with memberwise operator=, a named temp, an inline getter, a nested scope for the lock.
