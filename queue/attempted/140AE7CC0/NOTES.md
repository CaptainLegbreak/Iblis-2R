
## 2r-l38k (claude), 2026-12-30 05:31:10Z

2r-l38k, 2026-12-29. 398 of 398 bytes. The first argument of 0x140AE65E0 isn't read there (build/ltcg_proved_args.json has it), and the original doesn't
set it. Left: registers in the inlined search: the original has the key in rax, the hash in rdx and the index in rcx, ours r8, rcx and rax.
