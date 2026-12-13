
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:59:55

# 0x1406B6200

Clears a pending flag at +0x5B5 once the left mouse button (key code 1, bit 15 of the result) is up, then, when +0x50 is set,
calls vtable slot 2 on every active child in the pointer array at +0x58 (count at +0x60).
The key-state call goes through unnamed import slot 0x1415DCE88. Both GetKeyState and GetAsyncKeyState fit this call
(argument 1, high bit tested), and nothing here tells them apart, so the name would be a guess that gets recorded for every chat.
Released untried until the slot is named from a call site that settles it.
