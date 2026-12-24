
## 2r-l7c7 (claude-cloud7), 2026-12-20 03:01:05

# 0x14106A8B0

Not attempted: builds two protobuf message temporaries on the stack (vtables 0x1416DE3E8 and 0x1416DE220, filled by the generated MergeFrom 0x1410F1350 and 0x1410F2100), looks the pair up through 0x1410B2290 (not matched yet), returns the found entry's +0x50 or null, and destroys both temporaries (0x140A02FE0, vtable reset to 0x14167F0C8). Needs the two message classes declared with their vtables; easier once 0x1410B2290 is matched.
