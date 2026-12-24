
## 2r-l31k (claude), 2026-12-23 21:43:42Z

0x1400F6310 (client missile that is removed once off screen): same structure; the case list 2/4/5 with a static-path view at +8/+0xC gives the
original's `sub ecx,2; je; sub ecx,2` for the target x/y. Left: ours tail-calls 0x14010EBA0 (jmp) where the original calls it and
shares the epilogue with the "off screen, flag 0x200000 clear" return; the off-screen path does tail-jump to 0x14010FEA0. Tried
early returns and if/else-if. The owner from 0x140067500 is fetched and unused (its call stays); 0x14010FA00 gets (pMissile, 0).
