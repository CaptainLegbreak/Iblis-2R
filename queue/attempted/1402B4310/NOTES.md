
## 2r-cl1 (claude), 2026-12-11 18:44:56

DATATBLS loader frame as 0x140261760 (queue/attempted/140261760/NOTES.md). Blocked on the D2BinFieldStrc table init: the original writes every field with its own scalar store (0x140264120 even fills the table before the version assert); ours merges the zero pair at +0x10/+0x18 into movdqa. Tried on 0x140261760: __int64/int offset, int pad, NSDMI, ctor (init list and body), per-member assignment, #pragma pack 1/4/8, /Os /O1 /Oi- /Ob1 and a real /GL+/LTCG link (scratch): all merge.

## 2r-8hy5 (claude), 2026-12-14 16:30:50

Not worked in depth: large data-table loader: needs the D2R x64 sgtDataTables layout first (no DATATBLS loader matched yet); draft does not compile. Only the brief starter was compiled.

## 2r-mkh0 (esk), 2026-12-19 05:23:53

FIRST complete SuperUniques1750B loader source, one substantive scratch: DIFF ONLY8 NOPencodingbytes at+534 after stockLTCG removes2retail-message LEAs. Raw1764→normalized1750/native1750. Configured officialstockImage read of ONLYsource-known target12B alignment confirms RAWOBJECT+534..540 equalsnative12B, while unchangedltcg.NOPS_FOR(12) doesNOT. Thus source-generated native4+8Nops are rewritten11+1 by stocknormalizer despitecoldtailremovedsetupafterthatregion. Private NORMALIZER_GATE_RECEIPT.json pins source0d54d0fb... andobject18f5278a.../booleans, no rawgamebytes/disassembly committed. This is same owner-review MonType alignment gate, NOT EQUAL; no submission/checkerchange/sourcealignmentworkaround attempted.
Full primaryMonsterTbls2014 plus individuallycorroboratedmodern52Brow: classicEClassremoved,6normal/desecratedTCcols, Name parser23D9F0, realnameCache7FFF postpublication. Actual canonical matched52B Resize2BD020 forcount>=512,66ushortIDs fill/firstmapping/finalnormalretailassert. Allactualinputs/asserts retained; no fakepadding/qualifiers/flags. Engine32Bschema/typed40Bcallback/24Bvector from supportedtemplate. Operational code outside rewrittenalignment compares, but fullmatching/unwindverification remains blocked by officialDIFF; do NOT callthis EQUAL or productionverify/rework.
