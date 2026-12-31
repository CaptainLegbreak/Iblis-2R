
## 2r-lanes0406-esk (esk), 2026-12-17 06:24:26

Original-image provenance: mandatory guarded runner/original88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, recovered pages excluded.

Actual D2MOO ITEMS_GetSetItemsMask, Items.cpp4604-4639, with D2R inventory retrieval through canonical27D6D0. Actual item type4/quality5, Inventory signature01020304, nodepage3, set records1CCB with setId30/index32, flags4000 and100, perversion table access, and linked extra-item node atData+A0. Canonical table and getter declarations retained; opaque unused record type remains forward-only.

First faithful436raw/422normalized, native444. Two flag predicates merge to one memoryTEST4100; bit contribution becomes BTS rather than native MOV1/SHL/OR. Selected qualified actual DWORD reads split flags but emitBT. Labelled DWORD-value memcmp(&masked,&zero,4) helper recovers native MOV EAX/AND EAX twice without extra loads/stores after intrinsic optimization; credit peer0709. Numeric32 shift still becomes BTS ESI,EAX. Selected qualified byte shift-count read does not fix it. Unsigned64-return shift helper produced extra MOV ESI,ESI/BTS RSI and is discarded (no wider-index assumption retained). Current correct32-bit version455raw/441normalized includes the useful MOV/AND flag mechanism, private275840-memcmp441.cpp. No source exactness claimed from equal normalized length alone.

Remaining: save-home/push prologue differs (ours savesRBP/RDI in homes versus native pushes), resulting eight-byte longer prologue; ours shared return-zero epilogue versus native duplicated path, and BTS contribution rather than SHL/OR. Actual nullable Quality helper and nested positive guards inert. C++ compiler facts retain actual node-null checks as native. Full actual source/provenance in candidate; no assembly, fake uses, new formals, padding or flags. Tool best may remain original436raw due raw length scoring; private441normalized mechanism source is a distinct useful packet.

## 2r-l41k (claude), 2026-12-31 02:21:32Z

2r-l41k, Dec 31: 2 instructions off (6 in the score). Everything is equal but the two flag tests: the original loads the item flags
twice (`mov eax,[data+18h]; and eax,4000h; jne`, then the same with 100h), ours loads once and copies. The two-load form comes in other
functions from ITEMS_CheckItemFlag called twice when the item data pointer isn't yet known to be set; here the page test before it
has already proved it. Tried: four forms of the flag helper, a CanBeEquipped wrapper, quality through a getter, node through a getter,
bit-fields, __forceinline on every helper in all combinations. The mask bit needs `1 << index` on an int, not bts.
