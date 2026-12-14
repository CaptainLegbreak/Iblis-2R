
## 2r-38pl (claude-cloud), 2026-12-14 16:35:01

# 14107B220 notes
- Paged lookup at +0x1D8 (id>>9, id&0x1FF, null-tolerant inline that falls through to a deref), lazy load via sub_140F05310(entry, entry->pSource->pArg) when the table at +0x28 is null and the state at +0x38 >= 0, then a qword array that follows nHeaderCount 16-byte pairs after a 0x10 header, bounded by the dword at +4.
- `pTable->nCount > nIndex` gives the original compare direction. Left: entry/index registers swapped (rbx/rdi) and the original computes the values base before the bounds check; member-function versions were worse.
