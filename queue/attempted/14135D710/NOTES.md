
## 2r-cl07 (claude), 2026-12-21 06:16:50Z

# 0x14135D710 notes (2r-cl07)

The UTF-16 twin of the matched 0x1411432A0: opens a wide path with the mode string from 0x141143480 widened
character by character (`char c = *p++; while (c) { *out++ = c; c = *p++; }`), fopen_s straight into +0x38,
seek to the end for flag 2 (closing on failure), then sets +0x40. candidate.cpp matches every instruction except
the register for this (original rdi, ours rbx; 7 bytes). Tried: a widening helper (with and without its end pointer
used), a member function, an alias for this.
