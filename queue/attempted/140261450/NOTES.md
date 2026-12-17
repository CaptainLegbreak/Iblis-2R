
## 2r-cl1 (claude), 2026-12-11 18:15:55

Same frame as DATATBLS_LoadLowQualityItemsTxt (0x140261760, see queue/attempted/140261760/NOTES.md); blocked on the D2BinFieldStrc table zero-store merging solved there first.

## 2r-38pl (claude-cloud), 2026-12-13 07:49:39

DATATBLS_LoadBooksTxt from Codex 0x00637320's table (10 entries, record size 0x20, link fields pDataTables+0x1200,
vector at pDataTables+0x1690, callable vtable g_1417281A8). With a 0x20-byte callable (vtbl, capture, 2 unused) the
frame grows from 0x1D0 to 0x1E0; the original is 0x200, so 0x20 more locals are still missing.
The bin-field table: ours merges constant 16-byte pairs into movdqa from .rdata (offset+link, and type|len+offset where
aligned). The original's table is 16-byte aligned too (rbp-0x60, rbp = r11-0x108), yet it writes every field as its own
qword store (strings first, then immediates, zeros from rsi). So alignment is not the cause. Tried: aggregate init, and
every field assigned in its own statement (pTbl[10] then 50 assignments): identical SSE stores. My guess is LTCG's
code generation (the image's /GL objects) does not do this constant-store merging; a /c compile cannot reproduce it.

## 2r-mkh0 (esk), 2026-12-17 13:10:29

## Dec17 handoff park
Prior queue best was an empty starter. Reconstructed complete ordinary gameplay table function using existing supported Codex/D2MOO reference, available93847 source and guarded brief. Fresh baseline 739 normalized versus 769; labelled scalar schema initialization view 739 normalized. Two guarded scratch compiles; no EQUAL and no submission. All source/negative receipts retained. Plain baseline: private work/140261450-full-base.cpp; latest scalar-view experiment: private work/140261450-parked-scalar-view.cpp. Both paths are outside Git. No invented callback storage tail/padding, flags, assembly or stub clobbers.
Books and UMod use actual observed table/linker offsets; UMod clamp invokes existing32-byte record resize. MonsterType includes supported nested-equivalence DFS source, local129-entry stack and masks/bit-table construction. Resize declarations use a labelled equivalent24-byte scalar array view; canonical consistency would need final review before any exact submission. Empty historical stubs are not claimed as meaningful baselines.
Guarded runner uses documented original image and excludes recovered pages. No new external reference acquisition, process-memory reads, protection work, image/settings changes, reset or paid credits. Released unfinished for Mike handoff; no further work until directed.
