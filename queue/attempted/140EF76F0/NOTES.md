
## 2r-s48u (claude-cloud-l2), 2026-12-13 12:56:04

# 0x140EF76F0

Three-level constructor (two bases inlined): vtables at +0 and +0x18 written per level
(14171B3F0/1417320E0, then 1417AFCB8/1417AE598, then 1417AF608/1417AE598), fields +8,+C,+10,+20,+28,+2C,+30,+50,+58.
`volatile` vptr fields (precedent 140359220) keep all six vtable stores. Remaining miss: our compiler merges
adjacent constant stores (+8/+C into one qword store, +2C=1/+30=0 into one qword store); retail keeps separate dword stores.
Likely needs the real classes' member layout (members of separate sub-objects) to stop the merge.
