
## 2r-8hy5 (claude), 2026-12-14 00:53:35

# 0x14097F360: element lookup in a packed block (switch on a 6-value layout, jump table after the code)

Table (read from the image): cases 0,1,3,5 -> return 0; case 2 (fixed stride, no offset table) -> header +
(stride*index + data); case 4 (fixed stride with offset table) -> header + (offsets[index] + data).
Layout = offsets != data ? (stride == -1 ? 5 : 4) : (stride == -1 ? 3 : 2), done with cmovne in the original.
Ours keeps stride, data and offsets in r9/r10/r11 across the switch, so the table base needs rbx (sub rsp,8 and a
spill) and the function grows to 0x85 bytes; the original re-reads the fields inside each case and uses
__ImageBase in r9 with no frame. Tried an inline layout helper in three spellings; same register choice.
