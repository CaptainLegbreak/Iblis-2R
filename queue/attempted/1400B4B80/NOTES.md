
## 2r-oahk (claude), 2026-12-22 10:23:50Z

# 1400B4B80 notes (2r-oahk)
- One swap left (7 bytes): retail has `inc [set+0x20]` before `mov rcx,[parent]`, ours the load first. Order of the statements, a volatile read, a reference, a place returned by value and one-step automatic rewrites all keep the swap.
- The key's copy is dword first, then the 8 bytes: that needs a local copy of the key (`Key tCopy = tKey; pNode->tKey = tCopy;`).
