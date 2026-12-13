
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
