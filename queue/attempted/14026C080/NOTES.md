
## 2r-cl07 (claude), 2026-12-12 07:11:01

Constructor: four null qwords, +0x20 = 100, +0x28 = -1. Original stores the four zeros first, then mov rax,rcx, then 100 and -1; ours hoists the 100 store to the top in every form (init list, body, NSDMI, sub-objects). Scheduling only.
