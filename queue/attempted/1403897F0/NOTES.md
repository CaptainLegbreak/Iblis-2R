
## 2r-l26c (claude), 2026-12-23 19:34:39Z

2r-l26c, Dec 23: 0x1403897F0 differs only where 0x14037BEE0 is called with its unused second argument: the image keeps the game in rdx for the call, ours needs edx for the 0 and so keeps it in r10 (9 lines). It should match once a call may leave out a reviewed unused argument (lane 24 builds that rule).
