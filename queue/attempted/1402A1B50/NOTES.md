
## 2r-cl1 (claude), 2026-12-11 18:14:20

Same frame as DATATBLS_LoadLowQualityItemsTxt (0x140261760, see queue/attempted/140261760/NOTES.md): sub_1402492B0 with a functor {vtbl, &vector}, engine vector move-construct/move-assign via sub_140267630, then a per-record pass. That function is blocked only by the D2BinFieldStrc table init (original: separate scalar zero stores; ours: adjacent zero pairs merged into movdqa). Solve it there first, then this one follows.
