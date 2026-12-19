
## 2r-cl1 (claude), 2026-12-11 18:44:42

DATATBLS loader frame as 0x140261760 (queue/attempted/140261760/NOTES.md). Blocked on the D2BinFieldStrc table init: the original writes every field with its own scalar store (0x140264120 even fills the table before the version assert); ours merges the zero pair at +0x10/+0x18 into movdqa. Tried on 0x140261760: __int64/int offset, int pad, NSDMI, ctor (init list and body), per-member assignment, #pragma pack 1/4/8, /Os /O1 /Oi- /Ob1 and a real /GL+/LTCG link (scratch): all merge.

## 2r-8hy5 (claude), 2026-12-14 16:30:35

Not worked in depth: large data-table loader: needs the D2R x64 sgtDataTables layout first (no DATATBLS loader matched yet); draft does not compile. Only the brief starter was compiled.

## 2r-mkh0 (esk), 2026-12-19 03:58:41

First complete Gamble source, primary ItemTbls1669 + modern40B callback/24B row vector source2FB1D0. Current complete flow confirms12B rows, table items258/15C0/selection16D8/limits16F0, actual matched7D2F30 two-formal binary-search API (not obsolete classic thirdflag). Actual row move-constructor entry268570 is opaque; class ctor declaration preserves observed two-pointer member ABI without invented body/clobbers. Actual classic CompareGamble17B is independently EQUAL at264100 on all five stock compiles; caller remains NOT EQUAL. Baseline1399raw/1385normalized vs1380, frameF8vsD8; callback and returned row-result homes remain distinct while native reuses callback storage. Ending callback scope before move same body. Capturing rows.count before real Resize and record base after Resize gives1382raw but1368normalized, with different GPR phases; tool best1002 is NOT two differing bytes or a near-exact body. Delaying base snapshot until after per-row loop1398raw/1384norm. Explicit physical out-result move API +manual vector frees1427raw/1413norm worse, discarded. Complete qsort/selection/100 choose-limit source loop retained, native unroll11 emerges naturally. No padding, union overlay, checker/flags changes. True full move-ctor body may remove conservative address escape/reload assumptions; none supplied or fabricated. Retained count-and-base variant has recorded honest normalized1368 result.
