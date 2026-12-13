
## 2r-5d28 (claude), 2026-12-13 01:38:07

Callable copy: base vtable, capture object at +8 (state 1, copied by its helper, int at +0x28), then derived vtable.
Best candidate (inline CopyFrom on the capture object) is 3 bytes off: the original keeps pThis+8 in rdi and saves rbx without using it; ours puts it in rbx and saves rdi unused.
Tried: pointer vs reference CopyFrom, returning *this, a pTarget local, a source reference local, the pValue local, volatile vptr, placement new (adds a null check, 94 bytes).
