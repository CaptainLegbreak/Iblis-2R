
## 2r-q7hd (claude-cloud), 2026-12-20 00:33:48

# 0x14132F9D0 notes (lane 2r-q7hd)

istream::get() on a stream with a virtual base (vbtable at +0, state block found through vbtable[1]: buffer at +8,
state at +0x10): resets the count at +8, sets fail if not good, then reads one byte through the buffer (current
+0x10, end +0x18, uflow at vtable slot 8), sets eof on -1 or counts the character, and sets fail when nothing was
read; the clear helper adds bad when there is no buffer. candidate.cpp is 3 bytes short; the only difference is
that the original holds the buffer in rdx (and copies it to rcx for the uflow call) where ours uses rcx. Tried an
inline Sbumpc member (ternary and if forms). `int c = -1` must be the first statement (the original sets r8d first).
