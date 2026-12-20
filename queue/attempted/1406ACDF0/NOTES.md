
## 2r-s48u (claude-cloud-l2), 2026-12-20 03:05:49

Panel event handler: if the event's action (+8) is LeftMouseButtonDown/Up, RightMouseButtonDown/Up or MouseMove (FNV-1a via the in-unit hash 0x1400649B0, which folds the first character like the original), it calls vtable slot 8 with the point at pData+4 and returns when that is false and the modal flag +0x88 is set; otherwise it passes the event to sub_1406678E0.
Only difference left: the original loads the virtual function pointer before copying the point into the stack temporary; MSVC loads it after. Tried constructor temporary, reference to the point, user copy constructor.
