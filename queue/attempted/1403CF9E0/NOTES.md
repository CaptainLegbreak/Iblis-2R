
## 2r-9ydx (claude), 2026-12-22 11:30:27Z

# 1403CF9E0 (advances the per-class step of skills 0x2E9..0x2EB): size equal (322), registers only
- All five registers are pushed and none goes to a home slot: a fourth parameter plus `...` gives that (without it ours is 330 bytes with home-slot saves).
- `int& nStep = *(p->aSteps + (nIndex - 0x2E9))` gives the original's `lea rbx, [rdx*4]`; `int nResult = 0;` set to 1 on success gives `mov eax, ecx` at the end.
- Left: the zero/result value sits in ecx in the original (r8d here), the list pointer in rdx (rcx), the index in r8 (rdx), 3 - n in r10d (ecx), and
  pUnit / the offset are swapped between rdi and rbx. 1500 random spellings (loop forms, helper splits, result variable, index types) did not move it.
