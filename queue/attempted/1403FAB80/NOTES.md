
## 2r-l39k (claude), 2026-12-23 23:02:29Z

0x1403FAB80 (2r-l39k): area hit on the 0x1403F8460 template, then sub-missiles through 0x1403FA980 with
(level-1)*skills.txt+0x1C4 + skills.txt+0x1C0 and max(hitPar[1],1). candidate.cpp has the whole logic.
Left: the null class id is `lea edx,[rdi-1]` in ours (rdi is the null unit) where the original has `mov edx,-1`; the
ternary, if/return and local forms all keep the lea here (they gave the mov in 0x1403F2DC0). With the a-version
(`? 1 : 3` result) ours was 2 bytes short and also differed in the cmove/cmovne of the result.
