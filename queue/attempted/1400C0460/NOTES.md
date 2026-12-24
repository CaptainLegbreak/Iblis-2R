
## 2r-l24p (claude), 2026-12-24 02:14:37Z

0.94 by instruction. Left: r12 and r15 are swapped (the address packet+0Dh, used twice, gets r12 before the page value does), and at the first call
of 0x140279650 the argument setups come in another order. It needs argument 4 of 0x140279890 left out (in the reviewed table). Two inlined copies with an error local of their
own share a slot through a small Decode helper. Three rounds on the register order gave nothing.
