
## 2r-l17k (claude), 2026-12-22 08:40:05Z

## Lane 17, 2026-12-22
Best is 279 vs 276 bytes, 13 instructions. The value is built twice (stack local, then `new (pEnd) T;`), which forwards the constants as in the image. Left: five extra `movaps` copies of the constants into xmm2-xmm5, esi/edi swapped in the listener loop, and a loop nop. 2,300 generated edits found nothing better.
