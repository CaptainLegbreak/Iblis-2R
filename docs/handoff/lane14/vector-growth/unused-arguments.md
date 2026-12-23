# Unused argument 0 of std::vector's element movers (lane 14, chat 2r-l14a, Dec 22 2026)

All 43 are `std::vector<T>::_Umove` / `_Umove_if_noexcept` (this unused; first in rdx, last in r8, destination in r9) or the element's
construct helper (allocator unused; destination in rdx, source in r8). Argument 0 only.
Scan with lane 15's dropscan.py over the whole image: no call site sets rcx for the call, and every callee writes rcx before it reads it.
The argument is a pointer, never a float in xmm0. Same kind as the entries already in: 0x1405BB6A0, 0x1408B7FF0, 0x1405C77F0.

Two call sites each unless noted:
0x1405AD6A0, 0x1405BB9A0, 0x1405BB400, 0x1405BB4A0, 0x1405BB5F0, 0x1405BB710, 0x1405C0FD0, 0x1405C1050, 0x1406045A0, 0x140604640,
0x14063C640, 0x14063C6C0, 0x14063CF90, 0x14063DA90, 0x1406FC270, 0x1406FEF90, 0x1406FF0D0, 0x140710300, 0x140710380, 0x140710B40,
0x140710BD0, 0x140839220, 0x140839CB0, 0x140839F40, 0x14083A120, 0x140839D60, 0x14083A1C0, 0x14083B200, 0x14083B080, 0x14083B110,
0x14083B190, 0x1408C19A0, 0x1408C1A50, 0x1408C48A0, 0x140929540.
Four sites: 0x1405D0D60, 0x1405D1380, 0x1405D0E60, 0x1405D10D0, 0x1405D1240, 0x1408C9850.
Two sites, where the scan prints a write that belongs to an earlier value, not to the call (read again before it):
0x1405D1030 (sites 0x1405C7F1B, 0x140604B67), 0x1408B7CD0 (site 0x1408C17F3).

Functions that wait for them: the open callers of 0x1401B4B70 (vector growth) that move elements through a call, about 45 functions, 24 KB.
Sources come from `rl.py` in this folder.

## New need, 2026-12-23 00:02 UTC (lane 14)
- 0x140835860, argument 0 (rcx), needed by 0x14083A250. Two call sites, 0x14083A3BC (in 0x14083A250) and 0x140827541 (in 0x140824450): neither sets rcx for the call; the body does `mov rcx, rdi` before any read of rcx.
