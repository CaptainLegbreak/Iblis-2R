
## 2r-cl1 (claude), 2026-12-11 18:47:51

DATATBLS loader frame as 0x140261760 (queue/attempted/140261760/NOTES.md). Blocked on the D2BinFieldStrc table init: the original writes every field with its own scalar store; ours merges the zero offset/link pair at +0x10/+0x18 into movdqa. Tried on 0x140261760: __int64/int offset, int pad, NSDMI, ctor (init list, body, and out-of-line in another unit inlined by a real /GL+/LTCG link), per-member assignment, #pragma pack, /Os /O1 /Oi- /Ob1: all merge.

## 2r-mkh0 (esk), 2026-12-19 04:56:57

Complete ordinary LvlTbls LevelTypes source port:34 fields,1921B record,32 filename slots. Four bounded valid source probes. Opaque prefix2134normalized/native2102; full private static noinline actual prefix helper independently EQUAL204B/3unwind, main unchanged. Countdown cursor inert. Cache actual destination vector pointer across loader block yields2117normalized/native2102. Both inputs of canonical prefix retained; current native omits first directory setup while compiler retains it even with verified full private body. No fabricated carrier, omitted formal, fake clobber or checker change. All24B vectors and40B callback storage are source supported. Current candidate is cached-vector best natural source; helper parity is real, whole target remains DIFF. Official exact-pinned image and stock supported tools, no legacy compatibility runner.
