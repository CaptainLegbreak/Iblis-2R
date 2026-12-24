
## 2r-cl1 (claude), 2026-12-11 18:19:31

Same DATATBLS loader frame as 0x14021A860 (queue/attempted/14021A860/NOTES.md): functor {vtbl,&vector}, engine vector move. Blocked on the D2BinFieldStrc table init: the original writes each field with its own store (dwords for type/length, aligned zero qwords for offset and link, scalar r15). Tried on 0x14021A860: __int64 offset (ours merges offset+link into movdqa), int offset (no xmm but length+offset merge into one unaligned qword), int offset + int pad, default member initialisers, a constructor, unsigned/const types. Still open: what keeps the zero pair at +0x10/+0x18 apart.

## 2r-8hy5 (claude), 2026-12-14 16:30:15

Not worked in depth. Large 1.14d-paired loader (140272F30) whose body needs the D2R x64 layout of sgtDataTables and several cross-file inlined callees; codex_convert draft does not compile (undeclared D2ExperienceDataTbl and others) and its table offsets are 1.14d predictions. No DATATBLS loader is matched yet, so the shared data-table layout is the first job before any of these.

## 2r-mkh0 (esk), 2026-12-19 05:11:15

Dec19 FIRST full modern MonEquip source; complete primaryMonsterTbls3272 plus current28B Equip/508B MonStats and typed40Bcallback/plain32Bschema. Actual matched7D2F30 entirelower-bound source inlined (code/link/index role fullyknown, no inventedABI). Allactualretailasserts preserved. Four bounded probes: sizeof64 count3 loop forceinlinedsearch1548normalized/native1305 (compilerunrolls3slots); ordinaryinline search/intcount same; actualpointer-end range preservesrolledloop1335native1305; ordinaryoneslotsemantichelper/countdown re-unrolls1548. Bestsource pointer-end1335.cpp retained; frame270 correct, but postpassGPR/control/stridephase differs, not30isolated bytes. Full source known ordinary equipment validation, no opaqueunknownlogic/flags/checkerchanges/padding/qualifiers. Subsequent source mechanism could recover nativecountdown without unrolling; do not repeat fourinertshapes blindly. Currentcandidate restoredbest1335 before release.
