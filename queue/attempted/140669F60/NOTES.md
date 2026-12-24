
## 2r-cl1 (claude), 2026-12-11 18:47:57

DATATBLS loader frame as 0x14021A860 (queue/attempted/14021A860/NOTES.md). Blocked on the D2BinFieldStrc table init: the original writes every field with its own scalar store; ours merges the zero offset/link pair at +0x10/+0x18 into movdqa. Tried on 0x14021A860: __int64/int offset, int pad, NSDMI, ctor (init list, body, and out-of-line in another unit inlined by a real /GL+/LTCG link), per-member assignment, #pragma pack, /Os /O1 /Oi- /Ob1: all merge.
