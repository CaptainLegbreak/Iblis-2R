
## 2r-l38k (claude), 2026-12-30 11:42:06Z

## 2r-l38k, 2026-12-30

360 bytes, 55 of 98 instructions; the shape is right. It needs 0x14100F310's body in the unit (static noinline, equal at its own address, so match that one first): the original reads the settings through r8 after that call. Left: the switch on the topology takes ecx in the original because the mesh has moved to rdi; ours puts it in r8d, and so the settings leave r8. The mesh's triangle count must be written with `if (n < 0) return 0; return n;` for the `js` to the false return. g_0000000141E76BA0 is a table of drawing functions indexed by flags * 2 + (kind != 2). The sibling 0x14100F8F0 and 0x14100AD80 are matched.
