
## 2r-l38k (claude), 2026-12-30 11:00:48Z

2r-l38k, 2026-12-30: 9 of 96 instructions off with a table that has its own copy constructor, passed by value to two inline writers (32-bit and 16-bit indices). Left: the two calls with one index per item (0x140E947F0, 0x140E94D70, first
argument dropped) are tail calls in the image, though the table's address is taken elsewhere; and pItems is in r11 (ours r8). By-value without a copy constructor gives the tail call but copies 16 bytes at once.
