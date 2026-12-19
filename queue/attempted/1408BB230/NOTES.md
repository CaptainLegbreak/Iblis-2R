
## 2r-pty9 (claude), 2026-12-19 21:39:32

# Type-erased holder cast: 298 of 300 bytes

candidate.cpp is the closest source found. Under the PGO layout it is 2 bytes short.
Logic, calls, stack layout and the static-guard block all agree with the original.

What still differs:
- Register choice after the descriptor call: the original keeps the descriptor pointer in rcx (`mov rcx,rax`)
  and shifts the id in rax; ours reads the id into rcx and keeps the pointer in rax (3 bytes shorter).
- The 16-byte zero of the held type's name is `movdqu` here and `movups` in the original (1 byte).
- The descriptor copy in the base-lookup path is stored with `movaps` here, `movups` in the original.

Tried without change: holding the descriptor by pointer instead of copying it, swapping the compare
order, memset instead of the default constructor, an explicit name constructor, a Get() helper with the
manager loaded into a local, loading the conversion pointer first.
The sibling (1408BB100 / 1408BB230) differs only in the manager op (4 vs 5) and has the same gap.
