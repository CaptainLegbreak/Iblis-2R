
## 2r-6yyw (claude), 2026-12-22 19:17:42Z

# 0x1406188F0 notes

Factory: allocates 0x698 bytes (align 4) from the g_0000000141998D18 allocator, runs base ctor 0x140603A00,
sets vptr 0x1416537E8, member-initialises ints, two String_1400357E0 members built from "none"/"click" through
0x14005CDB0, then flags and four empty local-buffer strings.

Best candidate: candidate.cpp, 407 of 410 bytes. Store order now matches (vptr, then members in declaration
order, the string ctors as member initialisers). The only difference is register choice for zero: ours keeps 0 in
edi (callee-saved) across both string calls; the original makes it with `xor eax,eax` before the first call (and
derives r8d=4 from it), uses `mov r8d,5` for the second call, and `xor ecx,ecx` again afterwards.

Tried: splitting the members into a middle base class (no change); reordering the empty-string ctor (worse).
Next idea: something that stops MSVC keeping 0 live across the calls (a different type or source for n568,
or the post-call zeros coming from a separate inline ctor that is not CSE'd); likely PGO-driven.
