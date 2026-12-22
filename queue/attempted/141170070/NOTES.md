
## 2r-s48u (claude-cloud-l2), 2026-12-22 00:50:37Z

# 0x141170070: shared-object request (sibling of verified 0x14116FF30): get the shared pointer (0x141162AA0), call
0x14116B0D0(object, arg3, (u16)arg4), release, or return 0x3F4 when empty

candidate.cpp is the sibling's source with the call: 11 bytes left. After the call the original reloads the count
block into rcx, ours into rdx (`mov rdx,[rsp+0x28]; test rdx,rdx`). Likely the caller knowing 0x14116B0D0's
registers (LTCG); 0x14116B0D0 isn't verified yet, so the r8-r11 technique can't be used. Tried unsigned results.
