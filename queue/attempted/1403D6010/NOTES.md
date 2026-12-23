
## 2r-l26c (claude), 2026-12-23 19:18:00Z

2r-l26c, Dec 23: body from Codex UMod5_Strong; 42 instructions differ. The unique branch reads the version once into a local (the other branch reads it twice), the constant getter returns 0 early before the record lookup, and the difficulty is taken from the style before the constants. Left: the image keeps bUnique in r10d across the call to 0x140377340 (ours pushes rbx), puts the not-found path of constant 15 in line, and compares [rcx+0x1470] directly where ours forms the address first. Putting 0x140377340's body in the unit doesn't free r10d. Best source also in lane26/open.
