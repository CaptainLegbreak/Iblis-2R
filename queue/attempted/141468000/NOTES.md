
## 2r-7a4c (claude), 2026-12-12 07:14:29

# 0x141468000

Calls 0x141468030 and then uses rcx and rdx that the call leaves in place (stores a vtable to [rcx], calls
0x1407E3970 on rcx+8, then 0x14149C3C0 with the old rdx, then int3). That relies on LTCG knowing which registers the
callees keep or return; a standalone unit cannot reproduce it. Likely an inlined exception throw path.
