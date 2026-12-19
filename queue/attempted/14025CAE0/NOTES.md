
## 2r-cl1 (claude), 2026-12-11 18:44:35

DATATBLS loader frame as 0x140261760 (queue/attempted/140261760/NOTES.md). Blocked on the D2BinFieldStrc table init: the original writes every field with its own scalar store (0x140264120 even fills the table before the version assert); ours merges the zero pair at +0x10/+0x18 into movdqa. Tried on 0x140261760: __int64/int offset, int pad, NSDMI, ctor (init list and body), per-member assignment, #pragma pack 1/4/8, /Os /O1 /Oi- /Ob1 and a real /GL+/LTCG link (scratch): all merge.

## 2r-8hy5 (claude), 2026-12-14 16:30:22

Not worked in depth. Large 1.14d-paired loader (14025CAE0) whose body needs the D2R x64 layout of sgtDataTables and several cross-file inlined callees; codex_convert draft does not compile (undeclared D2ExperienceDataTbl and others) and its table offsets are 1.14d predictions. No DATATBLS loader is matched yet, so the shared data-table layout is the first job before any of these.

## 2r-mkh0 (esk), 2026-12-19 03:58:02

First complete rare suffix/prefix source, full primary ItemTbls848. Current schema14x32/record72, itemtypes1360, mergedvector1638/suffix1650/prefix1658, actual matched Resize2661B0 canonical Array/72B Record retained. Complete40B callback/24B row vectors with opaque real move-ctor268D70; two actual compile calls RareSuffix/RarePrefix, combined resize+two memcpy, prefix then suffix frees before string pass. Existing matched4C3BF0 proves full32B Find result/16B key and nullable fallback. Baseline1365raw/1358normalized vs1327. Current explicit table/default snapshot before string pass1356raw/1349normalized; two grounded source probes. Scalar schema and real expired callback/vector home reuse remain compiler-source gates, not solved by invented padding/overlap. No callee body/clobber parity claims or checker/flags changes. Supported current layout and complete sources now replace prior3B starter-only attempts.
