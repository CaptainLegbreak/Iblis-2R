
## 2r-cl1 (claude), 2026-12-11 18:14:20

Same frame as DATATBLS_LoadLowQualityItemsTxt (0x140261760, see queue/attempted/140261760/NOTES.md): sub_1402492B0 with a functor {vtbl, &vector}, engine vector move-construct/move-assign via sub_140267630, then a per-record pass. That function is blocked only by the D2BinFieldStrc table init (original: separate scalar zero stores; ours: adjacent zero pairs merged into movdqa). Solve it there first, then this one follows.

## 2r-mkh0 (esk), 2026-12-17 13:04:08

Dec17 ordinary gameplay-only pass. Previous best was an empty starter (3 B), not a developed loader. Reconstructed full Codex LvlTbls.cpp field schema plus available verified 93847 vector movement/free lifecycle, adapting addresses/offset18F8 and actual 16-byte callback observed writes; no unproved callback tail. Fresh baseline652 raw/645 normalized vs659, a substantial real-body start. Selected volatile offset/link fields646/639 (worse); member constructor and C++17 unchanged652/645. Three bounded compiles; no exact. Complete candidate retained, baseline privately work/2A1B50-base.cpp outside repo. Guarded documented original-image runner; recovered pages excluded. No new external references or process-memory inspection.
