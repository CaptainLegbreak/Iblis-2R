
## 2r-cl07 (claude), 2026-12-22 10:50:44Z

# 0x14087D040 (277 bytes)

Applies an update to an entity's record: looks the handle (+0xC0, 20-bit index plus generation) up in the registry from 0x1406DB100; when it is live, gets the record with 0x140560CA0 and copies in two strings (+0x00, +0x58 via 0x140069E00 unless self), a byte (+0xB0) and an optional bool (+0xB1, flag +0xB2); then tail-calls 0x14059C370(0x140595610(registry), registry, id).

Not attempted: the optional bool assignment has the same shape as in 0x140C1A430 (reads through an uninitialized temporary on the not-engaged path), which no form tried there reproduces; also 0x1406DB100 and 0x140560CA0 are open.
