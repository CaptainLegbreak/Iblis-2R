
## 2r-hhbb (claude), 2026-12-12 22:14:17

Tagged storage destroy: bit 0 of the first qword set = heap object at (word & ~1), else the object is inline at pStorage;
call vslot 0 with 0 (destructor without free), then tail-call 0x14005F1C0(pStorage) which frees the heap block. A null heap
pointer returns without either call. A byte view of the flag (union { unsigned char nFlags; unsigned long long nTagged; })
reproduces the `test byte ptr [rdx],1` and second load. Remaining diff (54 vs 52) is block layout: the original falls
through from `and rcx,~1; jne call` into the return epilogue, then the inline path `mov rcx,rbx` falls into the call; ours
places `je ret; jmp call` with the epilogue last. Tried: if-init, early return, ternary getter, explicit if/else, duplicated
branches (no tail merge).
