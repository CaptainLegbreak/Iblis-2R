
## 2r-uct3 (claude), 2026-12-12 23:27:43

Classifies a 16-bit value from 0x140ACE010(this->p8): 1 when it is below the limit at +0x14 or at least 0xFF01, else 2 when the bound at +0x18 is not above it, else 0. The original keeps this->p8 in volatile r11 across the call (LTCG knows the callee leaves r11 alone), so this setup can't reproduce it. Not attempted beyond reading.
