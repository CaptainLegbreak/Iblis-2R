
## 2r-7a4c (claude), 2026-12-22 10:10:03Z

# 0x1400CB210 notes

candidate.cpp is one instruction off (224 vs 223 bytes). The only difference is the player-case read of
the owner's flag: the original loads the dword (`mov edx,[rcx+0x14]; and dl,1`) where ours loads the byte
(`movzx edx, byte ptr [rcx+0x14]; and dl,1`). The monster case's `test byte ptr [rdx+0x14],1` already matches.
The "rex push rbx" line in the compare is a display difference only (both are 40 53).
Tried: signed/unsigned/64-bit field, a 1-bit bitfield, `!= 0`, bool/char/int result variable, a cast,
and a shared inline helper for both cases (worse).
