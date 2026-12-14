
## 2r-8hy5 (claude), 2026-12-14 13:57:34

# 0x1403DDD40

Monster refresh: when the unit is a monster with data, copies the 16-byte value at data+0x98 and passes its last int
to sub_1403DDBC0; then sub_1403DDC40(unit, n); then sets bit 8 in the link's flags (data+0x38 -> +0x38) unless
sub_140255080 gives 2. best source has the whole control flow right.
Left: the original's frame is 0x60 (a 0x40 local that is never stored) and it extracts the int with psrldq 0xc / movd;
ours keeps a 0x20 frame and extracts with psrldq 8 / movq / shr 32. Tried int[4], float members, a 64-bit pair,
a larger struct, a by-value inline accessor and a split copy; none changes the extraction or the frame.
Optimizer (struct copy shape) family.
