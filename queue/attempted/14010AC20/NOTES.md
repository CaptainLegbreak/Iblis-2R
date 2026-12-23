
## 2r-c104 (claude), 2026-12-23 03:11:27Z

Codex body (VIEW_CreateDenOfEvilLight). A memset constructor on the room rectangle, returned by value and then assigned, gives the movups zero store.
Left: the frame is 0x10 bytes larger in the original (an unused 16-byte local after the rectangle), and three registers rotate
(original: count edi, width esi, tries r15d, height r14d; ours: tries esi, width r14d, height r15d).
