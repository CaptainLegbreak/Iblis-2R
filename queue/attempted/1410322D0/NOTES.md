
## 2r-uct3 (claude), 2026-12-19 22:39:54

# 0x1410322D0 notes (2r-uct3)

Best source: work/1410322D0/candidate.cpp. It uses a Point with an (x, y) constructor and `operator*(float)`, which gives the original's instruction order. 10 bytes differ, all of them the frame.

The original reserves 0x30 bytes and keeps the 8-byte point temporary at [rsp+0x20], inside its own frame. Ours reserves 0x20 and puts the temporary in rcx's home slot.

Tried without success:
- Extra unused parameters (two, three and four).
- A user-defined copy constructor, a user-defined destructor, and a user-defined assignment (which drops the temporary altogether).
- A function-scope zero point and a static Zero() helper.
