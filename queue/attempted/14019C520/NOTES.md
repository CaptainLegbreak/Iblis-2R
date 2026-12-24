
## 2r-cx7a (claude), 2026-12-24 04:00:30Z

26 bytes: rbp and rsi are swapped (this against the loop counter i), and mov rdx,r11 / mov r8d,54h in the other order in the inlined strcmp. The random walk's copies of the compared characters settle the second (17 bytes left). The constructor takes (name, parent). Tried: this through a reference or local, counter outside, inline helpers, an empty loop; the swap never moved.
