
## 2r-7a4c (claude), 2026-12-22 18:55:52Z

# 0x14057FED0 notes

Owner method: emplace_back(0) on the byte vector at +0x38 (engine allocator 0x1406DC3E0, Allocate(size, 1); growth
cap 0xFFFFFFFF with 0x1401B4B70 as the length error; memcpy moves), then 0x1405394F0(this, value), returning the new
last byte (pLast - 1).

best.cpp is 19 bytes off, all one register swap: the original holds the insert point in rsi and the max/new capacity
in rdi, cl the other way round. Tried: declaration order (max first, max before pWhere), unsigned max, ++ then return,
explicit pNew + off, an STL-style growth helper, the vector as a member struct, and a separate _Emplace_reallocate
helper taking pWhere. Callee 0x1405394F0 is still open.
