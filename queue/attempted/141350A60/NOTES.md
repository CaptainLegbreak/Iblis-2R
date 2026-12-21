
## 2r-cl07 (claude), 2026-12-21 04:27:03Z

# 0x141350A60 (peer address as text)

Best: v2.cpp, 194 vs 193 bytes, block layout right. Left over: the address source's
vtable is loaded into r8 instead of rax for the GetAddress call, and the empty-string
block swaps rax/rcx (pData in rcx, the capacity constant in rax in the original).
v1 gets rax for the vtable but the wrong block order (189 bytes). Tried: early returns,
nested if/else both ways, a placement-new string ctor (with and without noexcept),
GetAddress returning by value with an inline destructor (v3). Callee prototypes: the
address formatter is declared with void* plus a differs line, as in 0x1413773F0.
