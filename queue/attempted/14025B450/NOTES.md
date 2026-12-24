
## 2r-cl1 (claude), 2026-12-11 18:47:37

DATATBLS loader frame as 0x14021A860 (queue/attempted/14021A860/NOTES.md). Blocked on the D2BinFieldStrc table init: the original writes every field with its own scalar store; ours merges the zero offset/link pair at +0x10/+0x18 into movdqa. Tried on 0x14021A860: __int64/int offset, int pad, NSDMI, ctor (init list, body, and out-of-line in another unit inlined by a real /GL+/LTCG link), per-member assignment, #pragma pack, /Os /O1 /Oi- /Ob1: all merge.

## 2r-mkh0 (esk), 2026-12-19 04:56:57

Complete ordinary LvlTbls Automap source port; five valid bounded source probes. Three real retail fatal checks retained (level name, tile name, nonzero cell count). Classic final counter postcondition has no current retail site; counter is bounded by cached total. Full generic Resize/Erase/memcpy remains. Real typed40B callback,32B output,44B input, true24B row vector. Baseline1815normalized/native1834; C++17 gives1812 and was discarded. Explicit physical hidden-result LoadRows retaining actual two-pointer construction entry is identical1815; native frame1D0 versus source1F0, expired callback/output home reuse unresolved. No fake padding/storage overlay/indeterminate reads/flags/checker changes. Current explicit-output source is semantically complete but not exact. Compatibility: official exact-pinned image and stock supported tools; no legacy runner.
