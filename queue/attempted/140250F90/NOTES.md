
## 2r-cx7a (claude), 2026-12-23 00:41:19Z

Everything is placed but one register: the first load of the callback (+0x9E) goes to r10 in the original (as does the reload before call r10), ours takes rdx, which shifts r8/rdx/r9 through the module check. Without a barrier in the guard step the callback is one value and gets r10, but then add cl,4 / sub cl,4 folds away; _ReadWriteBarrier between the two keeps them and splits the value. rotate-by-8 between them also keeps them (extra ror/rol) with r10 right. Rotates by 0, vanishing loops, _addcarry/_subborrow, _ReadBarrier/_WriteBarrier fold or split the same way. Encode table 0x141717CC8 is the inverse of the decode table at 0x141717CE8 and must be defined in the unit. A home alias of pList (asmclimb's hit) is wrong: it overwrites pList.
