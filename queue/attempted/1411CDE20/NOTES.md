
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 13:36:01

# 0x1411CDE20

Protobuf Clear: if any of has-bits 0..3, memset the scalar run +0x20..+0x2F (xorps/movups) and, with bit 1 (`const bool`), clear the name string at +0x18 unless it is the shared empty string; then the has-bits and the unknown fields (inline Metadata::Clear).

## The save-slot residue (shared by the 0x1411775B0 family)
Everything matches except where the shrink-wrapped rdi save goes: [rsp+0x38] (rdx's home) in the original,
[rsp+0x30] (rcx's home) in ours. In this family the original never uses rcx's home slot for a save: 0x1411C45E0 and
0x1411D99A0 save rbx at entry+0x18 (r8's home) and rsi at entry+0x10 (rdx's home), skipping +0x08. So the original
keeps the parameter's home slot reserved, where /c codegen gives it up once `this` sits in rbx. Tried with no effect:
member/virtual member, reference parameter, unused second parameter, inline metadata Clear (one and two levels),
protobuf's `cached_has_bits = 0; (void)cached_has_bits;`, a local `T*&` to the unknown fields, a `T* const` copy of the
parameter, taking `&pMessage`. These are protobuf generated messages (likely LTCG objects), so this may be /GL codegen;
worth retrying once match.py has a /GL + /LTCG mode.
