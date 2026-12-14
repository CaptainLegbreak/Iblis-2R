
## 2r-8hy5 (claude), 2026-12-14 15:38:02

# 0x140680310
Open the page at an index, walking back to the nearest available one (page list at 0xD8, packed qword at 0x544).
Same size and flow; the original keeps the list in r9 and the page in r8 and does not share the movsxd of the
index between the hit and miss paths, MSVC here uses r8/rcx and shares it. while and for forms both give ours.
Released as register allocation.
