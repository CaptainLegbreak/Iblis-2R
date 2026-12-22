
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 11:51:40

# 140C3BB30 (lane 4)
Clear flag +0x50, free +0x20 through the allocator (slot 4) when the +0x30 handle is >= 0, then shared_ptr-style decref of the rep at +8 (uses +8, weaks +0xC; slot 2 destroy, slot 3 delete-this).
best.cpp: 111 vs 113 bytes. Load +0x20 into a local before the allocator call (MSVC evaluates the argument first otherwise in the wrong place).
Two differences left:
1. The original stores byte +0x50 before the cmp of +0x30; ours compares first.
2. The weak decrement: original `lock xadd [rbx+0xc],edi; lea eax,[rdi-1]; test eax,eax; jne` (new value kept), ours folds to `cmp edi,1`.
Tried for 2: _InterlockedDecrement ==0 and !, ExchangeAdd -1 ==1 and -1 ==0, a named local, a separate Decwref(), unsigned long counters cast as in the MSVC STL. All fold to cmp 1.

## 2r-cx7a (claude), 2026-12-22 06:43:14Z

7 bytes at +0xa: the original clears the byte at +0x50 before 'mov rdi, rcx', ours after it (order kept with _ReadWriteBarrier; without it the capacity compare comes first). Tried volatile byte, volatile capacity (2 bytes longer), _WriteBarrier, bit-and.
