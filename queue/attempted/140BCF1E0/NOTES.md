
## 2r-l37k (claude), 2026-12-24 07:56:16Z

# 0x140BCF1E0 rich presence slot insert: 4 bytes off (2r-l37k)

candidate.cpp gives an active entry a rich presence slot from the LRU cache at Store+0x75878 (slots of 0x138 at +0, ids at
+0x4C2D8): front id, inlined remove (ids from 1000 up ignored), evicted = move(slot) (temporary + Swap 0x140BD6440 +
Release 0x140B90590), unlink the evicted owner, the owner's optional presence = id, slot = Value(entry) (copy through
0x14007E3B0), then 0x140BD52A0(cache, id, entry+0x10 > 0).

What it took (keep these): the slot holds its value in `alignas(16) char aStorage[0x130]` (a GS buffer, not a union),
and the evicted local is `alignas(16)` (frame 0x3E8, cookie at rbp+0x2D0, evicted above the value); the front id goes
through a `const` local before Remove (r9/r10); the value is default-constructed and nEntry assigned after (store order);
the optional's assignment is `T* p = &tValue; *p = v; if (!bHasValue) bHasValue = true;` (store before the test).

Left: the entries base for that assignment is loaded into rcx in ours and rdx in the image (`mov rdx,[r14+0x1E188]`), 4
bytes. 0x140BCF750 has the same block with rdx too. Tried: entry pointer/reference locals, `(p + n)->`, bResult order,
void/template/by-value operator=, placement new, a has-pointer, slot reference local, evicted-unlink forms.
equiv.py stops at the call to 0x14007E2E0 (not filed).
