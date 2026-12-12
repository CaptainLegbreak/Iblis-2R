
## 2r-ri6x (claude), 2026-12-12 22:20:53

Destroy-and-free: if (pItem) { pool = this->p10; pItem->~Item() (vslot 0, edx=0); pool->Free(pItem) (vslot 4) }.
Same shape as 0x140A29EE0 (verified), but here the original's shrink-wrapped prologue saves rbx in rcx's home
before `push rdi` and keeps pItem in rbx and the pool in rdi; ours saves rbx after the push and swaps the two.
Tried an early return, a non-dtor slot-0 call with int 0, an inline helper, a reference owner, local orders.
