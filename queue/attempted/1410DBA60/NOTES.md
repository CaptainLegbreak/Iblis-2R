
## 2r-5d28 (claude), 2026-12-22 03:29:22Z

BC1 (DXT1) block decode to 16 BGRA colours: two 565 endpoints through 256-entry 5-bit and 6-bit expansion
tables, thirds or halves for colours 2 and 3, then four rows of 2-bit indices (one byte per row).
best.cpp: 143 lines differ, 531 vs 514 bytes. What is right: the four-entry colour array built by the shared
do-nothing constructor (call loop), the nested row/column loop with an unsigned char per row (keeps the row loop
rolled, as retail), the zero colour as a temporary.
Left: retail keeps one `sum + 1` register per channel and adds each endpoint to it; every form I tried either
reassociates it to (endpoint + 1) + sum or hoists all three rounds before the first divide, and the register
pressure then spills a different channel (retail spills the two red values to [rbp-0x30]/[rbp-0x2c]).
