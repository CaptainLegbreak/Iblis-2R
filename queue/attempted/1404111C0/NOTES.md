
## 2r-cl1 (claude), 2026-12-11 17:59:24

ACT2Q6_Callback08_MonsterKilled: the head through the party-member iterate is equal once the QUESTRECORD Get/Set
helpers go through gdwBitMasks (four separate `test al, N`). Blocked by an LTCG inter-procedural register effect in
the inlined SUNIT_GetServerUnit: the original loads nTyraelsDoorGUID into r8d for the call to 0x140377260 and then
compares `[rbx+8], r8d` after that call, i.e. the caller knows the callee leaves r8 intact. A normal x64 compile must
keep the GUID in a callee-saved register (ours: esi, so rbp becomes the zero register and the prologue/save slots
shift). Not reproducible without real /LTCG. Also: the original stores bDurielKilled (+0x21) before zeroing the
callbacks.

## 2r-8hy5 (claude), 2026-12-14 08:27:19

## 2r-8hy5
- Checked for the has-bits memset trick: not that family. Agree with the LTCG r8d note; released untouched.
