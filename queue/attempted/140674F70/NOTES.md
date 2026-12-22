
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 06:44:30Z

# 0x140674F70 — lane 4 (2r-l4k9), released

best.cpp is the right size (233 B); 2 bytes differ, both stack offsets of the hidden return slots:
the original puts the first returned point at rsp+0x60 and the second at rsp+0x68, ours at 0x50 and 0x60
(our compiler shares the 1.0f clamp temporary's slot with the first return slot).

What works: verified 0x1401891A0 unit copied in (member marked noinline) so r10 survives the call; derived
widget struct after the 0x88-byte D2UIWidgetStrc; both returned points copied by assignment (gives the qword
copy and the shr split). Tried for the slot: declaring the points first, static_cast to const&, lifetime-extended
references, a named rect, a float& for the clamp result, a (0,0) initialised point. None moved the slot.
