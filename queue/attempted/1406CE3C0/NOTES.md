
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:14:34

# 0x1406CE3C0 (lane 2r-s48u)

Ctrl+M key handler: event key (+0x10) == 0x4D and the Ctrl key (VK 0x11) state & 0x8000, then toggles the state that
sub_140823E40 reports (result == 0), passes it to sub_140824160 and sub_14014C8E0, calls sub_1407CC450(1), returns true.
candidate.cpp is 104/103: only `bt ax, 0xf` (ours) vs `bt eax, 0xf` (retail), plus the order of two argument moves.
Not submitted on purpose: the import slot 0x1415DCE88 is unnamed, and a verified submit binds the name for everyone.
It is GetKeyState or GetAsyncKeyState (62 callers, mostly VK 0x10/0x11/0x12 modifier reads; one compares the result with
a saved short). Settle which before submitting, or a wrong name locks the slot.
