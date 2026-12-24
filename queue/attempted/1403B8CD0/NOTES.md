
## 2r-cl1 (claude), 2026-12-11 17:59:24

ACT2Q6_Callback08_MonsterKilled: the head through the party-member iterate is equal once the QUESTRECORD Get/Set
helpers go through gdwBitMasks (four separate `test al, N`). Blocked by an LTCG inter-procedural register effect in
the inlined SUNIT_GetServerUnit: the original loads nTyraelsDoorGUID into r8d for the call to 0x14032BC10 and then
compares `[rbx+8], r8d` after that call, i.e. the caller knows the callee leaves r8 intact. A normal x64 compile must
keep the GUID in a callee-saved register (ours: esi, so rbp becomes the zero register and the prologue/save slots
shift). Not reproducible without real /LTCG. Also: the original stores bDurielKilled (+0x21) before zeroing the
callbacks.

## 2r-8hy5 (claude), 2026-12-14 08:27:19

## 2r-8hy5
- Checked for the has-bits memset trick: not that family. Agree with the LTCG r8d note; released untouched.

## 2r-lanes0406-esk (esk), 2026-12-18 16:36:30

Fresh source-grounded helper campaign, after all three prior histories read: actual complete Codex a2q6.cpp597/0059D050 and paired93847 source, ordinary Duriel quest boss callback. Actual private matched377260 full body independently112B EQUAL removes prior preservedR8 GUID blocker. Actual empty D2Game_10034_Return source is Codex QUESTS.CPP2075, not invented removal. Debug/FX wrappers remain source-known opaque ordinary calls; no packet/network/protected downstream bodies investigated.
Six fresh scratch compiles: initial retained old flatmask condition normalized531/native543 because compiler merges four tests into TESTAL39. Restoring real QuestRecord.cpp18/BitManip.cpp138 Get/Set bodies with actual gdwBitMasks recovers four independent native TESTALs and normalized543 length. First remaining toolfailure is callback reference+FC because room-store/game-load/callbackLEA instructions have a different local order: native stores room88 then LEAR9(callback) then loads game8, ours loads game8/LEAR9 before room88 store. Genuine complete112B generichelper remains exact. No claim of full post-normalizer byte distance because reference failure stops matcher there.
Canonical actual2formalFX callback plus explicit genericpointer adapter inert; actual nested quest extension representation inert but retained as source-authentic. Explicit labelled compiler publication barrier gives different local order but still failsreference; discarded. Selected volatile publication view inert; removed. No padding/flags/fakeuses/unusedformals/check/settings changes.
Full correct-source543 version preserved in private campaign/4111C0-actual-source543-retained.cpp and currentcandidate; first531 source in campaign/4111C0-first531.cpp. Tool metric may prefer531 because later stopped on referencecheck; do not mistake metric preference for native phase reproduction. Further work should target real room publication / effect argument lifetime boundary, not repeat flat masks/privategeneric/emptyctor/qualifier grammar.
