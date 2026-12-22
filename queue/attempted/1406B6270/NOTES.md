
## 2r-8hy5 (claude), 2026-12-22 10:12:38Z

# 0x1406B6270 (scroll bar: where the cursor puts the thumb along the bar, 0 to 1)

candidate.cpp: the verified size getter 0x1401891A0 copied in as a local noinline body (the block of 0x140673810, which
gives the original's r10 kept across the thumb's size call); position from 0x140667CC0, the bar's size assigned
(`D2UIPointStrc tSize; tSize = ...` gives the 64-bit `mov r10,[rax]`), the thumb's size at 0x580, horizontal flag at
0x588; end = size + pos - thumb; the cursor (Point by value) minus half the thumb, clamped std::clamp-style to
[pos, end]; (v - pos) / (end - pos) as float. 230 vs 228.
Left: the original adds size + pos first (`lea r11d,[r10+rbp]; sub r11d,eax`), ours pos - thumb + size (2 bytes); the
position's out slot is [rsp+40h] in the original and the size's [rsp+50h] (ours the other way round). Other
associations (pos + size - thumb, pos + (size - thumb)) change the register plan (216).
