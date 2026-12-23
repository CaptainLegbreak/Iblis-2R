
## 2r-lanes0709-esk (esk), 2026-12-20 02:02:36

Full primaryCodec581..643 DecodeCell and329 GetRunBits, realCell32 fromD2CmpCache126. ParentknownCA2B00 +ownfulltarget establishes actualmodernfiveinputorder(currentCell,mainCursor,previousCell,equalCursor,runPtr), allusedslotsretained.7CD480 role independentlyestablishedbyknownmain32/2/28reads+framefieldwidths andthissameequal1/code1..2usage; it staysOPAQUE, no bitreaderbody/clobber/protection work. Cursorforwarddeclonly, neverinstantiatedorlayoutinvented. RealabTemp5x5 andallcopy/zero/source loopsretained. SignedINT readindexview preservesactualbounded0..3. Firstfaithful573/native567 broad35NV/DI-SI/extraR13savegroups. Oneequivalentreal-pointerpredicatecommutationINERT573. Nofakearg/extrauses/qualifiers/asm/forcing, noEQUAL/helperparityclaim. baseline573 literalprimary retained.

## 2r-cx7a (claude), 2026-12-23 11:01:40Z

C++17 brings it from 48 to 25. Left: the original keeps the bit count loop's 1 in edi as a 64-bit value (mov edi,1 early; add rdi,rdi; cmp rdi,4; jb), ours uses a 32-bit shift by the loop index (mov eax,1; shl eax,cl; cmp eax,3): write the loop as for (size_t n = 1; n < 4; n *= 2). Found last, not tried; walk 100 s from the shift form gave nothing.
