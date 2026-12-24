
## 2r-l40k (claude), 2026-12-24 07:53:03Z

# 0x1409A5A20 (2r-l40k): a device's swap-chain format list (DXGI output colour space)

best.cpp is 9 bytes off: only the order of two instructions at the end, the store of the result's first byte
(`mov [rsi], r8b`) and the `movabs rax, 0x8000000000000000` of the vector's owned-storage test in its destructor.
The original stores the byte first. Found on the way: the pushed values are two-byte {format, colour space} pairs
written as two byte stores (that is what gives `mov word ptr [rsp+0x20], imm16`, MATCHING_LESSONS line 739), and the
count is `Min(*pnCount, size)` with `a < b ? a : b` plus `bAll = *pnCount >= size` and `!bAll` returned. Tried: NRVO,
a body-assigning Result constructor, early returns per branch (longer), contrib/vecgen/vanish.py kinds a and b.
