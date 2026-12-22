
## 2r-cl07 (claude), 2026-12-21 03:50:33Z

0x140575CA0 (and its clone 0x140577C20 with release helper 0x140545710): erase entry nIndex of a 32-byte-entry vector
(begin +0x38, end +0x40) by moving the last entry into it: move-construct a temp from the last entry (+8/+0x10 nulled),
move-assign into the slot (release helper on the slot, then fields f18, p0, p10, p8), destroy the last slot, end -= 0x20,
destroy the temp. candidate.cpp is 181 vs 182: the original keeps the temp's +8/+0x10 values in registers and only
stores the temp's +0 and +0x18 before the first call; ours stores all four fields to the stack and reloads them.

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 07:06:50Z

# 0x140575CA0 — lane 4 (2r-l4k9), released

Now 182/182, 4 bytes off (was 181). The fix for the temp's fields: keep the verified 0x140085E30 body in the unit
(anonymous namespace, noinline, register technique) so the compiler knows the release helper does not touch the
temporary; the temp's +8/+0x10 then stay in registers as in the original. What is left: the original loads the
last entry's +0x10 before +8 (rbx first, then rdi); ours loads +8 first, with the same register for each field.
Every order of the move constructor that loads +0x10 first also swaps the two registers (4 bytes either way).
Tried: body assignments in 7 orders, nulling order, move-assign store order, take-and-null helpers.
The clone 0x140577C20 should take the same source with its own helper.
