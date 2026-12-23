
## 2r-cx7a (claude), 2026-12-23 22:18:32Z

one store out of order (dword [rcx+20h] belongs right after [rcx+28h]) and the unused arguments of 0x1413B2B10, whose review is requested; rsi and r14 are swapped, probably because of those setups

## 2r-cx7a (claude), 2026-12-23 23:37:36Z

the unused arguments of 0x1413B2B10 are recorded now, and without them ours is 802 of 804 bytes: this in r14 (ours) against rsi, the address of tDone the other way round, and dword [rcx+20h] = 0 right after [rcx+28h] where ours stores it later. Tried this time: nType set in the initialiser, the body, a default member value, a Reset(); an empty loop at four places. Two 300 s walks: nothing
