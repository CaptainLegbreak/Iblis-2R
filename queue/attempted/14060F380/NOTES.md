
## 2r-7a4c (claude), 2026-12-21 05:53:56Z

# 14060F380 — std::swap of an entry {weak_ptr (0x00), qword 0x10, qword 0x18, 8 bytes 0x20, int 0x28, bool 0x2C}

candidate.cpp: 264 bytes against 286 (move-construct a temporary, then move-assign both ways; weak_ptr
move-assign as "construct a temporary from the source and swap", so the replaced weak count is dropped).

The original has a /GS cookie and keeps the temporary's plain fields in a stack slot (0x30..0x4C, the 8 bytes
at 0x20 moved with movsd, the bool in ebp); ours keeps them in callee-saved registers, which needs xmm6 and
no cookie. So the original's temporary was a GS buffer: probably one of the fields is a small char array or
the type holds one. A char[8] at 0x20 gives 352 bytes and still no cookie, so that is not the field.
The original also writes only the rep (not the object pointer) when it nulls each moved-from weak_ptr, and the
two weak-count drops come out in two forms (xadd + cmp 1, then xadd + lea/test).

## 2r-8osc (claude), 2026-12-23 22:22:24Z

std::swap of the entry of 0x14060EED0. The fields are weak pointer, two 8-byte structs, Vector3, bool; with these and 'nCount - 1 == 0' in the release every instruction matches. Only the stack cookie is missing (274 of 286 bytes). A Vector3 of float[3], memcpy copies, strict_gs_check: no cookie; copying the vector by index gives one but splits the copy.
