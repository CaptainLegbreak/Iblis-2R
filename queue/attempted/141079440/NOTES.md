
## 2r-c104 (claude), 2026-12-20 12:55:11

# 0x141079440 (spatial hash set insert, returns a slot index through a hidden return pointer)

Member function (this in rcx, hidden return in rdx, key entry in r8). Hash x*73856093 ^ y*19349669 ^ z*83492791,
quadratic probe (step+1 each time), slot free when state (+0xC) < 0; the free slot gets the whole 16-byte entry and
++count (+0xC of the set).

candidate.cpp (for(;;) with an inline Equal helper and a break on found / after inserting) matches every byte up to
the epilogue (+0xA9). Only difference: the original stores the result `mov [rbx], r9d` before restoring rbx/rsi/rdi/
r14; ours restores rsi/rdi/r14 first, stores, then restores rbx. Tried: return-in-loop form (also gives je instead of
jmp at +0x7B), named result, default-ctor + assignment, out-param int* form, 8/16-byte result types, destructor on
the result type, C++17, signed index types. None moved the store.
