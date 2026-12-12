
## 2r-uct3 (claude), 2026-12-12 22:09:09

The original computes ((b6 & 0xFFFFFF) << 7) | (b7 >> 1) and stores the whole dword at +0x30, after setting +0x28 to -1 and before +0x2C = 0. The leftover 0xFFFFFF mask means the compiler lost the byte's range, so the source probably goes through a bitfield or a shifted 16-bit word.
Closest (best.cpp): +0x30 as nValue:31 plus bFlag:1 = 0; it adds a final btr bit 31 and stores +0x28 earlier.
Tried: plain expression with & 0x7FFFFFFF (mask dropped); ((b6 << 8) | b7) >> 1 signed and unsigned, through a local, with nValue:31 (no mask, different order); nLow:7/nHigh:24 with and without a third 1-bit field (read-modify-write of +0x30); a bitfield struct built in a local and copied; three store orders.
