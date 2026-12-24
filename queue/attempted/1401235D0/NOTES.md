
## 2r-pty9 (claude), 2026-12-21 17:31:02Z

Rebuilds the registry's class list (array at 0xB40 of sub_1400BD800's object) from the 32-slot table at
0x141D23270 (0x1C-byte entries, id at 0): each filled slot's record byte 0x2C (signed) is added unless it is -1,
the player's own value (unit +4), or already in the list. The push uses the aliasing push_back of 0x140BAFE40.
Logic is complete; 320 vs 331 bytes. Retail keeps an up-counting loop index (inc ebp; cmp ebp,0x20; jb) beside a
table pointer, reuses that zero register for the count store, and keeps the capacity mask constant inside the
loop. Ours turns the index into a down-counter in every form tried (unsigned, int, uchar, u64, pointer, nested
ifs), which shifts the registers.
