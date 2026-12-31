
## 2r-l38k (claude), 2026-12-31 01:49:37Z

2r-l38k, 2026-12-31. Source: docs/handoff/lane38b/140236D60.near.cpp, 620 of 634 bytes, 134 of 136 instructions; everything else equal.
Missing: two stores into the new monster data before the default object is copied over it, `mov [rbx+8Ch],r14` and `movups [rbx+9Ch],xmm0`.
They are the only two of the default constructor's stores that cross a 16-byte line; the ones that lie inside one 16-byte piece of the copy were removed.
So the original's dead-store pass saw the copy as 16-byte pieces, ours sees one copy and removes all of them.
What gave the rest: memset, then `new (p) D2UnitStrc`, then `*p = D2UnitStrc{}`; operator= declared `__declspec(noalias)` (both temporaries share the frame then);
the holder and the weak reference at 0x90 in a struct of their own (a member of a member keeps its store after the memset); for the monster data #pragma pack(4) and two nested 8-byte members at 0x8C.
Tried for the last two stores: new T, new T(), new T{}, memset first, temporaries, memcpy, once loops, pointers by reference, the data pointer in nested unions.
