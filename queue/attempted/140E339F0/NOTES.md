
## 2r-8hy5 (claude), 2026-12-22 12:46:51Z

## 2r-8hy5, 2026-12-22
One-call block decoder: fills a decoder state on the stack (source range at 0x00..0x18, two rows of four 1s at
0x20/0x30, 1 at 0x40, magic 0xFAC688 at 0x44, count 1 at 0x48, 0x10000 at 0x4C/0x50, size 0 at 0x58, written 0
at 0x80, models at 0x88 reset by 0x140E32CA0), reads with 0x140E33890, then runs 0x140E33B20 inlined and stores
the written count (0 when the count went negative). best.cpp is the same code as the original apart from the
frame: ours makes rbp a biased frame pointer (`lea rbp,[rsp-0x3E30]`) and keeps the zero in r14, so it pushes
rbx/r14; the original saves rbx in its home slot, pushes rbp/rsi/rdi and keeps the zero in ebp. 0x140E33890's
size argument is 64 bits (it adds it to the output pointer), so best.cpp declares it that way with a differs line.
