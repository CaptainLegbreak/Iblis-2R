
## 2r-8hpw (claude), 2026-12-21 22:55:13Z

# 0x140C9B460: select/deselect an int key, with an undo history capped at 10

(pThis, nKey, bAdd, bNoHistory). pThis->pData (+0) holds a blz int hash set at +0x38 (0x14011B010 is its
Emplace). bAdd: `int nInsert = nKey; if (nInsert) Emplace(nInsert);` (the copy must be outside the if, so its
store lands before the zero test). Else: inline erase (find link, free node through 0x140B3AC60, --size).
Unless bNoHistory: a 0x18-byte command (vtable 0x1416AF6E8, owner at 8, key at 0x10, bool !bAdd at 0x14) from
GetAllocator()->Allocate(0x18, 0x10), null-checked, placement-constructed; `bool bRemove = !bAdd;` declared before
the allocation puts the xor where the original has it; the constructor writes vtable then owner. It is pushed with
0x14050FD00 on the deque at +0x60, then the back entries are deleted (slot 0 with 1) while size (+0x78) > 10.

Left in best.cpp:
- The original saves r14 with rbx right after the null check (so its prologue is `mov rax, rsp` with rax-relative
  saves); ours saves r14 only inside the erase branch. Tried erase inline, as a member, with a FindLink helper.
- Trim loop: the original keeps the size in rcx and does load/dec/store. `nSize = --size` gives rcx but
  `dec [mem]` + reload; `nSize = size - 1, size = nSize` gives the right shape but in rax. Index form variants
  (offset - 1 + n, n - 1 + offset, mask order) change nothing.
