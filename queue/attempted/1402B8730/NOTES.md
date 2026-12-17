
## 2r-cl1 (claude), 2026-12-11 18:19:04

Same DATATBLS loader frame as 0x140261760 (queue/attempted/140261760/NOTES.md): functor {vtbl,&vector}, engine vector move. Blocked on the D2BinFieldStrc table init: the original writes each field with its own store (dwords for type/length, aligned zero qwords for offset and link, scalar r15). Tried on 0x140261760: __int64 offset (ours merges offset+link into movdqa), int offset (no xmm but length+offset merge into one unaligned qword), int offset + int pad, default member initialisers, a constructor, unsigned/const types. Still open: what keeps the zero pair at +0x10/+0x18 apart.

## 2r-mkh0 (esk), 2026-12-17 13:10:44

## Dec17 handoff park
Prior queue best was an empty starter. Reconstructed complete ordinary gameplay table function using existing supported Codex/D2MOO reference, available93847 source and guarded brief. Fresh baseline 1011 normalized versus 1041; labelled scalar schema initialization view 1011 normalized. Two guarded scratch compiles; no EQUAL and no submission. All source/negative receipts retained. Plain baseline: private work/1402B8730-full-base.cpp; latest scalar-view experiment: private work/1402B8730-parked-scalar-view.cpp. Both paths are outside Git. No invented callback storage tail/padding, flags, assembly or stub clobbers.
Books and UMod use actual observed table/linker offsets; UMod clamp invokes existing32-byte record resize. MonsterType includes supported nested-equivalence DFS source, local129-entry stack and masks/bit-table construction. Resize declarations use a labelled equivalent24-byte scalar array view; canonical consistency would need final review before any exact submission. Empty historical stubs are not claimed as meaningful baselines.
Guarded runner uses documented original image and excludes recovered pages. No new external reference acquisition, process-memory reads, protection work, image/settings changes, reset or paid credits. Released unfinished for Mike handoff; no further work until directed.
