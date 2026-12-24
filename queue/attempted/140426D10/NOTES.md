
## 2r-l22d (claude), 2026-12-23 23:56:03Z

Cost 5.2. Only the coin roll of a monster's strike count differs: the image leaves the unit type in ecx and uses that register as the 1 (`test cl, dl`, `mov r12d, ecx`), with the new seed in rdx; ours puts the seed in rcx and writes 1 out. About 150 written variants (type of the roll, of dwUnitType, switch, helper, goto, limited roll) and 2,400 searched ones didn't move it. The rest of the 1,600 bytes is equal.
