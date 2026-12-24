# Unused argument 0 of std::vector's element movers (lane 14, chat 2r-l14a, Dec 22 2026)

All 43 are `std::vector<T>::_Umove` / `_Umove_if_noexcept` (this unused; first in rdx, last in r8, destination in r9) or the element's
construct helper (allocator unused; destination in rdx, source in r8). Argument 0 only.
Scan with lane 15's dropscan.py over the whole image: no call site sets rcx for the call, and every callee writes rcx before it reads it.
The argument is a pointer, never a float in xmm0. Same kind as the entries already in: 0x14054CBD0, 0x140846AF0, 0x140558C40.

Two call sites each unless noted:
0x14053ED70, 0x14054CED0, 0x14054C930, 0x14054C9D0, 0x14054CB20, 0x14054CC40, 0x140552560, 0x1405525E0, 0x1405956D0, 0x140595770,
0x1405CCCD0, 0x1405CCD50, 0x1405CD620, 0x1405CE120, 0x14068C640, 0x14068F360, 0x14068F4A0, 0x1406A0600, 0x1406A0680, 0x1406A0E40,
0x1406A0ED0, 0x1407C8060, 0x1407C8AF0, 0x1407C8D80, 0x1407C8F60, 0x1407C8BA0, 0x1407C9000, 0x1407CA040, 0x1407C9EC0, 0x1407C9F50,
0x1407C9FD0, 0x1408504A0, 0x140850550, 0x1408533A0, 0x1408B7F70.
Four sites: 0x1405621B0, 0x1405627D0, 0x1405622B0, 0x140562520, 0x140562690, 0x140858350.
Two sites, where the scan prints a write that belongs to an earlier value, not to the call (read again before it):
0x140562480 (sites 0x1405C7F1B, 0x140604B67), 0x1408467D0 (site 0x1408C17F3).

Functions that wait for them: the open callers of 0x140177220 (vector growth) that move elements through a call, about 45 functions, 24 KB.
Sources come from `rl.py` in this folder.

## New need, 2026-12-23 00:02 UTC (lane 14)
- 0x1407C46A0, argument 0 (rcx), needed by 0x1407C9090. Two call sites, 0x14083A3BC (in 0x1407C9090) and 0x140827541 (in 0x1407B3350): neither sets rcx for the call; the body does `mov rcx, rdi` before any read of rcx.
