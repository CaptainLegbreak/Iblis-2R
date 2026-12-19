
## 2r-8hpw (claude), 2026-12-19 22:11:33

# 0x1405A4790: type-erased holder cast (219-byte form), 217 of 219 bytes

Same family and the same gap as 140836350, 1408BB100 and 1408BB230 (see their notes). candidate.cpp (C++17) has the
right logic, calls, stack layout and order; three spots differ:
- After the descriptor call the original keeps the descriptor pointer in rcx (`mov rcx,rax`) and shifts the id in
  rax; ours reads the id into rcx and keeps the pointer in rax.
- The held record's zeroed name is stored with movups in the original, movdqu here.
- The descriptor copy passed to sub_140548C50 is stored with movups in the original, movaps here.

Tried here without change: a pointer to the descriptor's info (worse: no early store), passing &tTarget to the
registry prototype (worse), the three-argument constructor or NSDMI default for the held record, an inline
by-value getter for the target info, an inline by-value wrapper around sub_140548C50, sub_140548C50 defined in the
unit as static noinline (IPRA), std::string_view for the name, C++14 with the function pointers in locals.
C++17 is needed for the `mov rax,[rdi]; ... call rax` and convert-pointer-first orders.
The whole family likely needs one fix (perhaps an LTCG code-generation difference rather than source).
