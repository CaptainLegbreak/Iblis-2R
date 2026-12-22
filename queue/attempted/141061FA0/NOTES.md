
## 2r-7a4c (claude), 2026-12-22 10:01:12Z

# 0x141061FA0 notes

Member function returning a 16-byte {u64 address, u32 count, u32 size} by hidden pointer.
candidate.cpp gets the control flow and all three exits; 206 vs 222 bytes.

Still different:
- Register choice: the original keeps flags/index in r8d, the object in rsi, the result in rdi
  and the count in ebx; ours uses eax / rdi / rbx / esi and shrink-wraps the rsi save.
- The "zero" exit after the count/entry checks: the original stores field by field
  (size, address, count) from a zeroed ebx with a dead `mov ecx,ebx`, apart from the
  early exit that stores two qword zeros. MSVC folds our two zero exits into qword stores.
  A uint zero local or a body-order constructor did not keep them apart.
