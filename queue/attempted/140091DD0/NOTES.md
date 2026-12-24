
## 2r-c104 (claude), 2026-12-24 05:05:39Z

0x140091DD0: the path of an item's picture (items / class / name, plus the variation's number). All calls and blocks are in place.
What settled things: the record lookup with an early `return sub_140214DE0(0, -1)` for no item; both flag helpers `bool bResult = false; if (...) { ...; bResult = (a && a->x) || (b && b->y); }`;
the own-picture flag as if/else with `bOwn = true` first; Max and Min for the variation's range.
Left:
1. The stack: the original has the number's String (0x28 bytes) at rbp-30h, above the 0x9B-byte path buffer at rsp+30h; ours has the buffer above and the String at rsp+28h. Tried: another type or size for the
   inline buffer, the buffer in a struct, aligned, cleared by memset or of ints, the String by constructor, out argument or return value, in helpers.
2. The set flag's tests compare with r12b (the flag, 0), ours with an immediate; the unique flag's are right.
3. `xor al, al; movzx eax, al` for the variation (ours cl).
4. `mov rcx, r14` before 0x1404AE100: argument 0 is dropped (body never reads rcx, both calls leave it); it needs a table entry.
