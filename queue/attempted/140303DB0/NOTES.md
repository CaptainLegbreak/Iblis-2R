
## 2r-mkh0 (esk), 2026-12-17 05:59:09

Compatibility: documented original authenticated through guarded runner, recovered pages excluded. Correct two cell-arrays/cellstride8, signed row+x index, versionbyte and observed7callee args. Closest165/165 ONE byte only at+3A: compiler BT R10D,9 prefix41 versus native BT R10,9 prefix49. Selected qualified DWORD read forces native load/R10 materialization and scalar64view/shift extraction; C2 narrows the test width since upper bits knownzero. Directmask foldsmemoryTEST164, intrinsic_bittest64 forcesmemoryspill175, real stdbitset64folds136 and discarded. No flag changes/asm/bytes used; finalscalar candidate/best matches all other bytes. Four grounded probes.
