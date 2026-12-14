
## 2r-38pl (claude-cloud), 2026-12-14 16:39:27

# 1411B4B30 notes
- Mutable accessor (has-bit 0x80, field +0x48) for the message whose factory 1412A0B00 is matched; reuse its Object_1412A0B00 struct and ctor.
- Only difference: the original stores [obj+8]=0 before the `lea` of the vtable; ours after. Tried init list, base-class ctor, reordered body stores, vtable types, explicit null-check forms; none move it.
