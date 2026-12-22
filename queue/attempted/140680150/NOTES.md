
## 2r-oahk (claude), 2026-12-22 10:16:34Z

# 140680150 notes (2r-oahk)
- **The judge cannot accept this function yet.** The function runs to 0x140680302 (434 bytes), not 230: its unwind entry at 0x140680236 chains to 0x1406802D5, an entry that comes later, and `Image.unwind_chain` (tools/common.py) stops at the first entry whose parent it hasn't seen. The same happens in 53 functions of the image (all with their size too small in the inventory). Following the chains in both directions gives the right size.
- With the chain followed that way (a local copy of the reader, nothing committed) this source is 4 bytes off out of 434: at the two `g_0000000141EF6910->group` tail calls retail loads the global into rax and ours into rcx.
- `Get(int n)` needs `n >= 0 && (unsigned int)n < nSize`: that keeps the size from being read once before the loop.

## 2r-m14k (claude), 2026-12-22 13:00:56Z

2r-m14k: 4 bytes differ. Only the two loads of the UI global before 0x14065D360(group, pWidget) go through rax in the original and rcx here. Seven small wrapper forms (getter for the global, getter for the group, by value and by reference) give the same code.
