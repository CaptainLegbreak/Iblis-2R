
## 2r-ri6x (claude), 2026-12-12 22:20:53

Destroy-and-free: if (pItem) { pool = this->p10; pItem->~Item() (vslot 0, edx=0); pool->Free(pItem) (vslot 4) }.
Same shape as 0x140A29EE0 (verified), but here the original's shrink-wrapped prologue saves rbx in rcx's home
before `push rdi` and keeps pItem in rbx and the pool in rdi; ours saves rbx after the push and swaps the two.
Tried an early return, a non-dtor slot-0 call with int 0, an inline helper, a reference owner, local orders.

## 2r-t06m (claude), 2026-12-16 14:10:30

Destroy-and-free: if (pItem) { pItem->~Item(); pOwner->pPool->Free(pItem); }.

Improved best distance from 26 B to 13 B:
- Omitting the `pPool` local (`pItem->~Item(); pOwner->pPool->Free(pItem);`) reproduces the exact shrink-wrapped prologue (`mov [rsp+8], rbx; push rdi; sub rsp, 0x20`) and register roles (`pItem` in `rbx`, `pOwner` in `rdi`), matching every byte from +0x00 through +0x16.
- Only difference (13 B from +0x17): standalone MSVC cannot prove `pItem->~Item()` does not modify `pOwner->pPool`, so it keeps `pOwner` in `rdi` (`mov rdi, rcx`) and loads `[rdi+0x10]` after the destructor call, whereas the original loads `mov rdi, [rcx+0x10]` before the call.
- Any form that hoists `pPool = pOwner->pPool` into a local before `~Item()` (plain local, RAII guard, `Pool::Delete` template, `DestroyAndFree(pItem, pPool)`, explicit vtable structs, `pVtbl` local first, `__restrict`, `volatile`, C++17) swaps `rbx`/`rdi` and moves the `rbx` save after `sub rsp, 0x20` (26 B diff).
- C++17 comma expression `pOwner->pPool->Free((~Item, pItem))` evaluates vtable before `~Item` (68 B); C++14 comma expression gives the same 13 B diff.

Likely LTCG interprocedural alias/hoisting of `pOwner->pPool` across the virtual destructor call.
