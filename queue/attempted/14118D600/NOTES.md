
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 13:30:26

# 0x14118D600

Protobuf Clear with two sub-messages of the same type (both cleared by 0x140D69D40), then the has-bits and unknown fields. Same family as 0x1411775B0 and 0x1411877B0: with `const bool` for bit 1 and memset for the has-bits, everything matches except the shrink-wrapped rdi save slot ([rsp+0x38] in the original, [rsp+0x30] in ours; 2 bytes). See 0x1411775B0 for the variants tried (member function, virtual, reference, unused second parameter, inline metadata clear).
