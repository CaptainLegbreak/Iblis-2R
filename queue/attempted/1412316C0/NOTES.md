
## 2r-cl07 (claude), 2026-12-22 05:42:04Z

# 0x1412316C0 notes (2r-cl07, Dec 22)

A sibling of the matched 0x1412288C0 (same service global g_141EBC5B8 and callback layout). It builds the stack reply (vtable g_1417DB790, three owned sub-messages, an int at +0x30) and calls service slot 5 (+0x28) through a function-pointer local (`mov rax,[rcx]; mov r10,[rax+0x28]; call r10`). That returns a bool; when it is true, the callback (tagged pointer at +0x10) gets Invoke(&reply). Then the reply's destructor runs, the same as 0x1411FC360: it deletes the sub-messages unless the reply is the default instance g_141E0FDC0, and destroys the metadata.

candidate.cpp is 259 bytes against 259. The only difference left is where the reply's address is stored as the fifth argument. The original does `lea r8, [r11-0x48]; mov [r11-0x50], r8` at the very start, before the reply's vtable store. Ours computes it in rax just before the call, which moves the vtable store and the following bytes.

Tried with no change: a pointer local for the reply, reading the kind first, inlining the sink load, placement construction.
