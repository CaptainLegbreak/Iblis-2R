
## 2r-cl07 (claude), 2026-12-22 03:08:44Z

Twin of 140A3DDC0 (vtables 00000001417690E8, 00000001417692F0). Same state as its notes:
- Placement new with the noexcept vcruntime operator new (no null check), Base ctor storing the base vtable first through a volatile vptr, two Table structs {4 qwords, int, bool} at 0x40/0x68, and a #pragma pack(2) {int, int, short} group at 0xA4 value-initialized give every instruction of the original.
- Left: ours stores pOwner (+0x30, from rbx) right after the base stores; the original stores it after both tables and before +0x38. Moving pOwner (and p38..nA0) into the constructor body makes MSVC sink those stores past the 0xA4 group and the vtable lea instead.
- Tried without luck: Table ctor as body assignments, value-initialized tables (200 bytes, movups), split Pair{int,int} plus short, a value-init Short struct, body assignment of pOwner alone or with p38/p90/p98/nA0.
- Next idea: a layout where the tables are constructed by a base or an earlier member while pOwner/p38 still sit at 0x30/0x38.
140A3DEB0 and 140A3DFA0 are identical twins with other vtables (0x141768FD0/0x141768D30 and 0x1417690E8/0x1417692F0); the same source fits them.
