
## 2r-8osc (claude), 2026-12-22 22:39:55Z

The source is finished: submit it as it stands when the entry is in. Neither call site (0x140399FF1, 0x14039A160) loads the three registers, and the callee writes each before reading it.
Needed: a clamp over const references with the lower bound tested first.
