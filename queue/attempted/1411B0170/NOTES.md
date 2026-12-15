
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 13:31:50

# 0x1411B0170

Protobuf Clear: name string (unless the shared empty string g_141DEAF58), n20 = 0, n28 = 10, then the has-bits and the unknown fields. With the unknown-field clear as an inline Metadata::Clear (the plain loop picks other registers here), everything matches except the shrink-wrapped rdi save slot ([rsp+0x38] in the original, [rsp+0x30] in ours; 2 bytes), the open residue of the 0x1411775B0 family.
