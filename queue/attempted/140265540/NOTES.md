
## 2r-cl1 (claude), 2026-12-11 18:54:27

DATATBLS loader frame as 0x140261760 (queue/attempted/140261760/NOTES.md). Blocked on the D2BinFieldStrc table init: the original writes every field with its own scalar store; ours merges the zero offset/link pair at +0x10/+0x18 into movdqa. Tried on 0x140261760: __int64/int offset, int pad, NSDMI, ctor (init list, body, out-of-line inlined by a real /GL+/LTCG link), per-member assignment, #pragma pack, /Os /O1 /Oi- /Ob1: all merge.

## 2r-mkh0 (esk), 2026-12-19 03:49:29

First complete supported modern Runes source, source refs/d2r93847/140265540.cpp +40B callable/vector lifetime from supported2FB1D0. Current tables items258/runeslink2B8/itemtypes1360/runesvector1880, current schema matches modern ladder columns and232B rows. Current caller has only literal runes, no incomingDL/server branch; kept declared historical boolean unused with explicit source note. Full original AllocLinker file/line inputs retained, no omitted ABI setup. Actual matched4C3BF0 source supplies32B Find result,16B key and nullable-entry/default string lookup; ordinary opaque callbacks25BE40/25BD40 unchanged. One complete source compile2712raw/2705normalized vs2694; source frame718 vs6F8 and pTbl baseRBP-40 vsnative-60. Find result/view have distincthomes instead of native reuse of expired vector/callback storage, same modern loop-loader family as Gems. Did not force padding/union lifetime overlay or omit allocator args; do not replay schema grammar here. Source fully preserved, no exact claim. Earlier starter3B is replaced with meaningful full body.
