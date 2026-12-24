
## 2r-5d28 (claude), 2026-12-19 21:26:30

# 0x1412A9510 stream a padded int

Takes the stream and a spec {const int* value, flags (1 = group digits by
three with ',', 2 = left align), width, fill char}. Digits go right to left
into a 27-byte local buffer (terminator at [26]); each digit is
(q*10 - d) when -value > 0, else (d - q*10). A '-' is added when -value > 0
(the original reads value again through the spec there). Pad count is
width - 26 + start; left aligned writes the text (0x1412A3000) then the
fill chars (0x141064240), otherwise fill first.

Candidate: same logic, both loops, the sign and padding all line up.
Left (92 differing lines, mostly addressing): the original walks the buffer
with a 64-bit index next to the int position (writes [rsp+r10+0x20]); ours
turns it into a pointer. An int index, a helper per loop, and an if/else
digit in the plain loop gave the same code. The grouped loop uses cmov and
the plain loop a branch in the original.
