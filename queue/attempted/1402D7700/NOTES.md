
## 2r-8hy5 (claude), 2026-12-14 00:00:44

0x1402D7700: compares the data's value at +0x18 with the remaining amount from 0x1402D7780's formula (base minus ceilf(amount/40)). The original keeps the data pointer across the ceilf call (rsi) and returns an int built in edi; inline getters for the amount and the data, in either order, with bool/int returns get within 1-2 bytes in size but keep reloading the data pointer.
