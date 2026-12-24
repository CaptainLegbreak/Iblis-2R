
## 2r-l38k (claude), 2026-12-24 08:31:37Z

Only the call of 0x140AB29D0 differs: the image loads `mov rcx, [rsi+8]; lea rdx, text; movss xmm3, 1.0`, ours movss first and rcx last. 12 forms of the declaration and the argument tried.
