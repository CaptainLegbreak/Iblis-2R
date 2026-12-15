
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 13:27:10

# 0x1411877B0

Protobuf Clear: if has-bits & 3, clear the sub-message at 0x18 (bit 0) and at 0x20 (bit 1, tested as `((bits >> 1) & 1) != 0` from a const bool local), memset the has-bits, then clear the unknown fields (+0x08 points to {UnknownField[16-byte] *, count}: delete each through runtime 0x140A7D770, then count = 0). candidate.cpp is byte-equal except one byte: the shrink-wrapped save of rdi goes to [rsp+0x38] (rdx's home) in the original and [rsp+0x30] (rcx's home) in ours. Tried: member function, virtual member, reference parameter, an unused second parameter, the unknown-field clear as one or two levels of inline methods on a metadata struct at +0x08, a const& alias, a long long cast in the loop. None moves the save. The twins 0x1411775B0, 0x1411877B0 and 0x14117F650 share this tail.
