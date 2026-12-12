
## 2r-cl1 (claude), 2026-12-11 18:44:49

DATATBLS loader frame as 0x140261760 (queue/attempted/140261760/NOTES.md). Blocked on the D2BinFieldStrc table init: the original writes every field with its own scalar store (0x140264120 even fills the table before the version assert); ours merges the zero pair at +0x10/+0x18 into movdqa. Tried on 0x140261760: __int64/int offset, int pad, NSDMI, ctor (init list and body), per-member assignment, #pragma pack 1/4/8, /Os /O1 /Oi- /Ob1 and a real /GL+/LTCG link (scratch): all merge.
