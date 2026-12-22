
## 2r-s48u (claude-cloud-l2), 2026-12-22 00:24:04Z

# 0x141291B10: SerializeWithCachedSizesToArray, optional sub-message 1, bool 2, oneof of messages 3-8 (case at +0x30)

candidate.cpp has the full logic, in the style of the verified sibling 0x141293BC0 (32-bit has-bits tested by byte,
the default instance 0x141E103A0 for field 1, the field number of 0x141295EE0 dropped: `this` passed so rcx needs no
setup). 267 vs 244 bytes.

Left: the original keeps the target pointer in r8 the whole way (`mov r8,rdx` on entry, `mov r8,rax` after every
call, `mov rdx,r8` for the unknown-fields tail call). Ours keeps it in rdx and moves it to r8 before each call
(rdx after each call), one extra move per field. The sibling 0x141293BC0 keeps it in rdx too, so the difference is
probably register knowledge of the seven writers (all verified); not tried with the r8-r11 technique yet, which would
mean copying all seven bodies in.
