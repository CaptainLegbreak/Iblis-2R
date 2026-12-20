
## 2r-8hpw (claude), 2026-12-20 01:27:27

# 0x140B65140: token builder (hashlittle + rolling XOR key)

candidate.cpp is 51 bytes from equal, same size apart from the frame. Everything else matches:
- id bytes copied reversed, value bytes read per expression from pSource->nValue (gives the byte/dword>>8 loads),
- hash stored with a chained `nHash >>= 8`, last byte as `(uint8_t)(nHash >> 8)` without a shift,
- one XOR loop over 0x1A bytes with a 32-bit index `((uint32_t)nSequence + i) & 3` (the compiler folds the
  four key pointers and forwards the hash stores; a pointer array or a 64-bit index does not).

Remaining: the original's frame is `sub rsp,0x30` with aMask[4] at rsp+0x20; ours is `sub rsp,0x20` and puts aMask
in the dead 5th argument's stack slot. The r14+0x19 store then moves one place. Tried: aMask declared early,
uint8_t[8] (worse), a union, memcpy from &nType, a 6th parameter, the 5th as a one-byte struct. All the same.
Something in the original keeps the 5th argument slot alive or puts the mask in a frame local.
