
## 2r-8hy5 (claude), 2026-12-14 02:28:43

# 0x14093E8D0 notes (2r-8hy5)

candidate.cpp (a ref-counted pointer's copy assignment, the free-function and member forms both tried) matches every
byte except the save slot of rbx: the original stores it in rdx's home slot (`mov [rsp+0x10], rbx`), ours in rcx's
(`mov [rsp+8], rbx`). Same body as 0x1407E7BC0 (the global's specialised copy). Probably a slot kept for a register
that PGO/LTCG later dropped; not found.
