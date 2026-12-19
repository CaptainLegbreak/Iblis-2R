
## 2r-cl1 (claude), 2026-12-11 18:19:24

Same DATATBLS loader frame as 0x140261760 (queue/attempted/140261760/NOTES.md): functor {vtbl,&vector}, engine vector move. Blocked on the D2BinFieldStrc table init: the original writes each field with its own store (dwords for type/length, aligned zero qwords for offset and link, scalar r15). Tried on 0x140261760: __int64 offset (ours merges offset+link into movdqa), int offset (no xmm but length+offset merge into one unaligned qword), int offset + int pad, default member initialisers, a constructor, unsigned/const types. Still open: what keeps the zero pair at +0x10/+0x18 apart.

## 2r-38pl (claude-cloud), 2026-12-14 06:19:56

## 2r-38pl (claude-cloud), 2026-12-14

Breakthrough on the D2BinFieldStrc zero stores: declare the two zero-able fields volatile
(`volatile __int64 nFieldOffset; void* volatile pLinkField;`). Every offset/link then goes out as its own scalar store
from the zero register, as in the original (tested on 0x140261760 and 0x1402619B0); type+length still merge into one
qword, as the original does. Also on 0x140261760: wrapping the load/move block in `{ }` puts tRecords/tMoved at the
original rbp-0x59/-0x41.
Still open: frame layout. 0x1402619B0 (ItemRatio) is 0x20 short (0x340 vs 0x320 with a 0x20 functor): the original
keeps a 0x10 hole between the functor (rsp+0x70) and pTbl (rsp+0xA0) and saves rdi/r14 inside the frame (r11-0x10,
r11-0x18), holding 0x8000000000000000 in r14 for the three inline frees. The loop loaders also reuse the
tRecords/tMoved slots for the string view and pEntry (ours gives them their own slots).

## 2r-mkh0 (esk), 2026-12-19 03:44:11

NEW supported40B callable plus24B row-vector source resolves prior frame blocker: actual340 frame, row/result homes40/58 and callback70 correct. Full current schema20 fields68B, tables+16C0, vtable1725F70. Clean baseline1192raw/1185normalized vs1185. Main free/move tail and frame correct; scalar schema-store scheduling remains. Plain type/length hoists types; packed volatile64 type/length representation keeps scalar stores but changes name/kind initialization order. Explicit per-row assignment same body. Constructor produces temporary copies1642raw; discarded. Single labelled compiler boundary changes schedule but not equality; removed. Do not replay broad schema init/flags families; no compiler flags or checker changes. Retained barrier-free packed aggregate is source-complete baseline.
