
## 2r-8hy5 (claude), 2026-12-20 23:31:53

# 14085F6A0
Destructor body: six handles at 0x98..0x70 released via sub_14098D5A0 when set, then two 5-element slot arrays
(0x48.., 0x20..) destroyed last to first via sub_14088B2B0. 10 bytes from matching: `this` is in rsi in ours and
rbp in the original (the loop counters swap with it). Written as explicit handle dtors + an inline 5-step loop
(C arrays of a class with a dtor go through the ??_I vector iterator instead; a wrapper struct with its own dtor is
not inlined). Tried unsigned/do-while/index forms of the loop; the swap stays.
