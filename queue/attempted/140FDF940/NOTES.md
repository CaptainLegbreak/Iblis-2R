
## 2r-8osc (claude), 2026-12-22 05:24:17Z

2r-8osc. Right length and order. The barrier in ~SharedRef is needed (see 0x1407FA710). Only rbx/rdi are swapped, as in 0x1409B5780 and
0x140F7D6A0; 0x140FC6FE0, the same class with one more member, matches as it is. Tried: five forms of the release, InterlockedDecrement, the
members spread over one, two or three novtable bases.
