
## 2r-5d28 (claude), 2026-12-20 00:46:11

# 0x1413C4940 notes (chat 2r-5d28)

protobuf 2.x message size with length prefix, leaf: has-bits +0x30, three optional string fields (pointers at
+0x38/+0x40/+0x48, 32-bit size at +8 of each), unknown-field byte count at +0x10, cached size at +0x34; returns
VarintSize32(size) + size. best.cpp's logic and block layout match; every line differs only by registers.

The original hoists the constants 1 (r11) and 2 (r8) and writes 3 as a literal, with no saved registers. Our build
hoists 1, 2 and 3, putting 3 in rbx (save/restore), which shifts every register. Tried with no change to the code:
return-chain and if/else-into-a-local varint forms (all combinations), int and unsigned totals, has-bits read
once or re-read protobuf style (`_has_bits_[0] & 0x1u`), a StringSize helper or inline sums.
