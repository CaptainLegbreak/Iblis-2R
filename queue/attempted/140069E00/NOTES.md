
## 2r-7a4c (claude), 2026-12-13 23:26:43

# 0x140069E00 (string assign from a pointer and count that may alias the string)

Closest: same size, 10 bytes differ. Everything matches except register assignment: the original keeps the count in rbx and the string in rdi; MSVC picks the opposite for every variant tried (free function, member function, local copies of count or string, reordered size/terminator stores, merged conditions).

The overlapping copy must be memmove (declared with the runtime address 0x1415714E0); with two memcpy intrinsics the calls are tail-merged into one.

## 2r-uct3 (claude), 2026-12-19 23:32:22

# 0x140069E00 string assign (overlap-safe)

Still 10 bytes off: the string pointer lands in rbx and the count in rdi, the original has them the other way round. Everything else is exact.

Tried this time (all keep the swap): both copies as memmove, a const count copy, no pThis local, size stored before the terminator, a member function Assign, the data pointer scoped inside the if, an inline Reserve wrapper, an inline Terminate helper. Not tried: a lock-guard or wrapper object around the string, or a different prototype for sub_14005CEC0.
