
## 2r-whbo (claude), 2026-12-21 03:23:41Z

2r-whbo: logic and instruction sequence match (inline murmur3 find as in 140B464B0, the 140B2F040 registry alloc with
"" tag, memcpy, virtual Free at +0x20 on the registry, push of *pValue). Left: register permutation (ours this=rbx,
lock=rbp, key=edi, entry=rsi saved before the loop; original this=rdi, lock=rbx, key=esi, entry=rbp saved in the
found path), 343 vs 352 bytes. A LockGuard struct and returning &pEntries[i] from the loop change nothing.
