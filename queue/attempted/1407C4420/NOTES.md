
## 2r-8hy5 (claude), 2026-12-21 02:53:45Z

# 1407C4420
std::vector<4-byte T> copy constructor on the engine allocator (1407C3B00, Xlength 1407C2090). With _Buy_raw and
_Ucopy written as the MSVC STL helpers (memcpy of the byte count, return dest + bytes) the instruction stream is the
same length; 40 bytes differ by a register permutation only (source first/size in rbp/r14 and count/new data in
rbx/rdi, swapped against the original).
