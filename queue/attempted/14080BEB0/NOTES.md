
## 2r-c4q7 (claude-cloud-c4), 2026-12-15 03:27:36

Lookup of a 24-byte entry {void* pObject; float aKey[3]; pad} whose key equals a 3-float key; when found and the index
is not g_0000000141D38140, calls sub_0000000140817440(pObject, pOwner->pTarget) and returns true.
Blocker: the original compares each float with `ucomiss xmm0,[..]; jne next` and NO `jp`. Under the fixed flags
(/fp:precise) every C++ form we tried emits `jp; jne` (`!=`, `!(a==b)`, a while with `==`, a bool flag); `<`/`>` forms
give comiss/ja. Only /fp:fast-style semantics drop the parity test, so this file may have had a different float model,
or the compare is some construct we have not found. Rest of the body (loop shape, register use) is close; candidate.cpp
is the `!=` form. Sibling 0x14080BF70 is the 4-float version with the same blocker.
