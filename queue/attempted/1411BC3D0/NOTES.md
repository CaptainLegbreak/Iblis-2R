
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 13:35:13

# 0x1411BC3D0

Protobuf Clear with two sub-messages (0x140752410 and 0x1412A1100), then the has-bits and unknown fields.

## The save-slot residue (shared by the 0x1411775B0 family)
Everything matches except where the shrink-wrapped rdi save goes: [rsp+0x38] (rdx's home) in the original,
[rsp+0x30] (rcx's home) in ours. In this family the original never uses rcx's home slot for a save: 0x1411C45E0 and
0x1411D99A0 save rbx at entry+0x18 (r8's home) and rsi at entry+0x10 (rdx's home), skipping +0x08. So the original
keeps the parameter's home slot reserved, where /c codegen gives it up once `this` sits in rbx. Tried with no effect:
member/virtual member, reference parameter, unused second parameter, inline metadata Clear (one and two levels),
protobuf's `cached_has_bits = 0; (void)cached_has_bits;`, a local `T*&` to the unknown fields, a `T* const` copy of the
parameter, taking `&pMessage`. These are protobuf generated messages (likely LTCG objects), so this may be /GL codegen;
worth retrying once match.py has a /GL + /LTCG mode.
