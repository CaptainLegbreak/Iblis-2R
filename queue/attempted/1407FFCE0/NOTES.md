
## 2r-whbo (claude), 2026-12-13 08:14:34

# 0x1407FFCE0

Timer constructor: QueryPerformanceFrequency into a local; seconds per tick = 1.0 / (double)(unsigned)frequency, or 1e-06 when the frequency is 0; the two counts at +0x08 and +0x10 are cleared; returns this.

Same size, 8 bytes differ: the original keeps the frequency in rdx, ours in rax (which shifts the unsigned-to-double path). Tried a ternary, if/else, an accumulator local, an inline SetFrequency(this, n) member and an inline GetFrequency() helper; all choose rax. Register choice, likely LTCG.
