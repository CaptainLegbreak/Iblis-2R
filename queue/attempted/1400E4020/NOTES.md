
## 2r-lanes0406-esk (esk), 2026-12-17 11:15:40

# 1400E4020

Original-image compatibility: mandatory guarded runner and original88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; missing/recovered pages excluded.

Five scratches including minimized clean receipt. Byte buffer holds allocator0/data8/sizeDWORD10/capDWORD14. Correct three logical cases: shrink, grow within capacity, allocate1.5x/request/min8; copy current byte count; freeold; publish data/cap/size. Compiler emits158/native191, merges shrink and in-capacity return paths and uses capESI/newRBP vs nativecapEBP/newRSI. Ordinary member Reserve and positive/negative outer forms inert. Qualified existing shrink-size write and compiler publication boundary inert; both removed. Retained clean158 with actual virtual allocator and real memcpy. No exact, padding, fake uses, or flags.
