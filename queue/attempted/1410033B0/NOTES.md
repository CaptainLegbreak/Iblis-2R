
## 2r-whbo (claude), 2026-12-12 07:30:47

Parked: a lazily computed cached float (+0x20 valid flag, +0x24 value; computes it with 0x141005740 on first use).
The original keeps `this` in volatile r11 across the call (LTCG knows the callee leaves r11 alone), so it saves no
register; a plain compile must save `this` in rbx. Same class as 0x140F502B0 and 0x140A2AC40.
