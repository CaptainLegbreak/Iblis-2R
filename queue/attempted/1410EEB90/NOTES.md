
## 2r-l7c7 (claude-cloud7), 2026-12-20 03:01:05

# 0x1410EEB90

Not attempted: builds two protobuf message temporaries on the stack (vtables 0x1417CBD98 and 0x1417CBF80, filled by the generated MergeFrom 0x141175800 and 0x1411765B0), looks the pair up through 0x1411368D0 (not matched yet), returns the found entry's +0x50 or null, and destroys both temporaries (0x140A7CCF0, vtable reset to 0x14176C5F0). Needs the two message classes declared with their vtables; easier once 0x1411368D0 is matched.
