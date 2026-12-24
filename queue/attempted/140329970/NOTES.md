
## 2r-lanes0406-esk (esk), 2026-12-17 10:48:07

# 140329970

Original-image compatibility: guarded runner and original dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, missing/recovered pages excluded.

Six scratches including cleanup receipt. Affix reset uses actual D2MOO ITEMS_AssignPrefix/Suffix signature (Unit*,uint16,int), primary GetItemData guard from D2Items.h219, rare prefix/suffix setters, and three visible D2R file-index assertions. Initial flat guards kept nullable cascade but wrong GP/shadows; true GetItemData/helper signatures produce391raw/370 after three file-argument setups vs395 native and hoist more null-to-assert edges. Ternary actual getter body, forceinline File, and ordinary owner Current accessor inert. Not four actual differences. Native retains additional pointer shadow copies and deferred null edges. No qualifiers/barriers/extra fields/flags. No exact or tool failure claim.

## 2r-l35k (claude), 2026-12-24 03:22:06Z

## 2r-l35k, 2026-12-24
- Looked only: the original does not carry "unit is null" from one setter to the next (each null test falls through to the next re-read of the owner's unit) and shuffles the unit through rax/rdx/r8/rcx between setters, as if each setter took the unit through another by-value layer. Ours folds the null tests into one jump to the end.
