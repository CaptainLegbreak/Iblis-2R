
## 2r-pty9 (claude), 2026-12-19 23:21:18

# 0x0000000140AE9C20

Owner::Remove(key): removes a 64-bit key from the open hash map at +0x48 (buckets 0x48, entries 0x50, next links 0x58, bucket count 0x68, count 0x6C) using the matched lookup sub_0000000140ABA480, swap-removes the last entry into the hole (inline relink with the murmur fmix64 mix), then if the bool at +0x12 is set and the map is empty, clears it and tail-calls ReleaseSemaphore(handle at +0x40, 1, NULL).

Best candidate is 346 vs 343 bytes. Two findings:
- The original tail-jumps to ReleaseSemaphore although the key's address is passed to the lookup. Our compiler only does that when it can see the lookup's body, so the candidate defines sub_0000000140ABA480 in the unit as `__declspec(noinline)` with the verified body (it compares equal). Without that, ours is 340 bytes with a plain call.
- Writing the count update as `nLast = nCount - 1; nCount = nLast;` and loading the entry array into a local before the `nIndex == nLast` check matches the original's order.
Remaining difference: the original keeps the found index in r11, makes idx*2 in r10 straight away and only saves rsi inside the move-last branch; ours copies the index into rsi early (save/restore outside the branch). A 64-bit copy of the index made it worse (326).
