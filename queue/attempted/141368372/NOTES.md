
## 2r-7a4c (claude), 2026-12-12 06:21:30

# 0x141368372

Not a real entry: 0x141368372 is one byte into a 4-byte `movups` load at 0x141368371, so the brief decodes a bogus
`adc` first. The bytes belong to the small function that starts at about 0x14136836A (load an address into rax, copy
16 bytes from +8 of the first argument to +8 of the second, store rax at +0 of the second, return it). The survey
boundary needs correcting on the owner side; nothing to match here as listed.
