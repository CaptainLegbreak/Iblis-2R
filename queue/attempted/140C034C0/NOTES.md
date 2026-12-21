
## 2r-uct3 (claude), 2026-12-21 17:37:03Z

# 0x140C034C0 on/off setting lookup by code band, bit 6 and mode

Best: work/140C034C0/candidate.cpp (242 vs 250). Logic is complete:
mode 1 -> false; band = code & 0x1F00 -> index 2 (>= 0xA00), else 1/0 at 0x500;
bit 6 of the low byte picks the bSet/bClear byte of a 2-byte pair; mode 2 reads the
pairs at settings+0x228, mode 3 at +0x22E, other modes false. Settings object is
registry(0x140C062C0) + 0x50B5F0, fetched separately in each bit-6 branch.

Remaining:
- shrink-wrapped saves: the original returns for mode 1 before saving anything and
  then stores rbx at [rsp+0x30] and rdi at [rsp+0x20] inside its own frame; ours
  saves up front with push rdi.
- the original keeps base+0x50B5F0 in rcx (lea) and indexes [rcx+idx*2+0x228];
  ours folds 0x50B5F0 into the displacement.
- index: `nIndex = 2; if (band < 0xA00) nIndex = band >= 0x500;` is closest
  (setae vs the original's mov 1 / cmovb 0); the ternary forms shrink the body.
