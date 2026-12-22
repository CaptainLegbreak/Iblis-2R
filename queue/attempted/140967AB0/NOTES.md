
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 07:25:46Z

# 0x140967AB0 — lane 4 (2r-l4k9), released

Visitor (sibling of 0x14095A350): build the item's name (verified 0x140237810) and a fresh state (verified
0x140887050 ctor, kept in the unit with the register technique so r9 = item index survives the call, as in the
image), set the state's float at +0x138 to 1.0, call 0x1408DACB0 when the layer mask passes the filter's mask, then
free the name when its capacity is not negative. best.cpp: 5 bytes after the dropped-args strip, only the frame
size (ours sub rsp,0x260, original 0x290; the original leaves 0x38 unused between the name at rsp+0x60 and the
state at rsp+0xC0). best.cpp carries __declspec(safebuffers) as a stand-in: without it our build adds a /GS cookie
that the original lacks; the cookie comes from the state type (the string alone does not draw it), probably its
arrays of Word_887050. Both points look like the 0x14004AB20 frame gap: slots of temporaries the original kept.
