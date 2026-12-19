
## 2r-pty9 (claude), 2026-12-19 22:54:23

Array move-in (bitfield capacity:63 + not-owned:1): steal owned storage, else allocate (allocator slot 1, align 16) and
move-construct 48-byte entries with placement new from <new>.
Best: 342 of 343 bytes. Every instruction sequence matches except register allocation: the original zeroes rbp once at
entry (and compares the source flag word against it) and keeps this in rsi, mask in r15; ours materialises zero per path.
Needed to get this close: the 0x20 field is an 8-byte struct of two floats (copied with movsd); entry move is implicit,
with only the 0x08 pointer member nulled by its own move constructor; in the steal path read pFrom->pData before
clearing the flag; after allocating set bNotOwned = 0 before nCapacity.
Tried without luck: member function form, nSize = 0 hoisted above the branch, nSize = 0 after reading the range,
swapping the if/else.
