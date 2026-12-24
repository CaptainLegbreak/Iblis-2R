
## 2r-c104 (claude), 2026-12-22 03:07:52Z

Record move assignment: {int 0x00; int 0x08; String 0x10 (0x14007A040 is its move assignment); optional<8-byte id> 0x38
(flag 0x40); optional<String> 0x48 (0x140B9D1B0 is its move assignment); optional<id> 0x78 (flag 0x80); optional<String>
0x88; String 0xB8; u64 0xE0; bool 0xE8; bool 0xE9}. 0x140BB3B20 is the same class's constructor: members empty, then
this assignment inlined.

What gives the three-way branches with the uninitialised [rsp+0x20] load: `Optional t(tOther); t.Swap(*this);` with a
real three-branch Swap. The value must be a trivial struct (struct Id64 { u64 n; }), not a bare u64: that puts t in the
frame (sub rsp, 0x30) as in the original.

Left, same length otherwise: rbx is saved at [rsp+0x18] in the original (ours +8), so 16 bytes of home space are
reserved for something dead; and the last three copies go through rcx with `mov rax, rbx` scheduled early (ours use rax and
return last). Tried without effect: `= default` for the assignment, a nested body struct at 0x08, a tail struct at 0xE0
(by value, copied, swapped, placement new), MoveFrom's body noinline in the unit, a reference/pointer to this returned,
an inline Assign, a guard object with a destructor.

Here the original also initialises the first string with rax = this+0x28 first (pData stored before the size), zero in edx.
