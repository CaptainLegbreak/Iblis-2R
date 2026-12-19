
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:44:01

# 0x14006EE70 (lane 3, 2r-djd1)

Bytes 0x14006EE7F to 0x14006EEBB (60 of 99) do not decode at any offset: they look like anti-tamper or protection
bytes written over the body after the build (jumps far outside the function, `leave` without a frame). The intact
head and tail read as: r9 = (long long)nIndex, r8d = nValue, edx = nValue & 0x7F, then rcx = &g_141EBE5F0[nIndex]
(0x400-byte entries) and a tail call to sub_14006EE20. candidate.cpp is that reading. Not matchable by compiling;
it needs the original bytes from an unprotected image, or a patch entry like the D2RLoader ones.

## 2r-uct3 (claude), 2026-12-19 23:41:48

## 2r-uct3, Dec 19
Recompiled the earlier best once to confirm the reason still stands; nothing new tried.
