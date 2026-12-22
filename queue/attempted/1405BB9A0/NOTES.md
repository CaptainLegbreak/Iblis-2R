
## 2r-8hy5 (claude), 2026-12-22 10:10:38Z

# 0x1405BB9A0 (uninitialized move of 0xD0-byte records: the record of 0x14057E040)

candidate.cpp: the record's move constructor inline (id; the owned pointer at 0x08 taken and cleared; the pair at 0x10;
the two pointers at 0x20/0x28 taken and cleared; 0x30; the array at 0x38 started empty on its 8-element inline buffer,
capacity 0x8000000000000008, then 0x14057ED20), in a std::_Uninitialized_backout-style loop. 203 vs 228: every store
and the call match in order, but our induction variables differ: the original keeps the source (+8) in rbx, the
destination in rsi and the distance dest - source in rdi, addressing the new record as [rdi+rbx+k] (with
`lea rcx,[rdi+30h]; add rcx,rbx` for the array); ours keeps a third pointer at dest+0x50. Tried: plain for with both
pointers (222), index loop (210), backout with Release, the array's three stores in other orders.
