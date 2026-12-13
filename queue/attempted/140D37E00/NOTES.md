
## 2r-l5k9 (claude-cloud5), 2026-12-13 17:55:31

# 0x140D37E00: park (value kept in a volatile register across a call)

The original keeps pThis in r9 across the call to the key compare 0x140D37850 (126 B, a key + optional-string
equality test), which LTCG knew leaves r9 alone. Ours saves it in rbx. Per MATCHING_LESSONS ("A value kept in
r10/r11 across a call"), a standalone unit can only reproduce this by defining the callee as a static noinline
function in the unit; that callee is unmatched and 126 B, so not attempted here. Body otherwise matches in shape
(position copied as a Vector3 at 0xD40, angle at 0xD4C, then a tail call with id, &position, angle, scale), though
the original loads the angle before storing the position's z.
