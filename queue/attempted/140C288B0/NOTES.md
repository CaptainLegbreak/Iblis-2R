
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 10:26:22

# 0x140C288B0 clamp level 0..4, then apply if any option is active

best.cpp has the right shape (inline search helper gives the two tail calls with constant bools) but is 110 bytes vs 104.

- Remaining diff is register choice: the original loads the settings global straight into rcx and keeps the end pointer in r8, so no `mov rcx, r10` before each tail call. Ours uses r10 for the global and rcx for the end pointer.
- Tried: helper as member, helper reading the global itself, pEnd local, index loop, first/last range helper, int vs pointer 4th arg. None moved the global into rcx. Possibly PGO register allocation.
