
## 2r-8hy5 (claude), 2026-12-21 00:51:15

# 1406C4B00 subtitle time parse (2r-8hy5)
Splits "hh:mm:ss,mmm" in place on ':'/',' into 4 parts, strtol (0x141582208) each, fall-through switch *60,*60,*1000, sum. 215 vs 217: the original keeps the text pointer in r10 and initialises the part counter (rdx) after the length test; ours keeps the counter in r10. Tried counter types, a pointer loop, comma-for init.
