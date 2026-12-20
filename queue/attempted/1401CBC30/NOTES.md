
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 02:48:16

# 0x1401CBC30 (sequence-mode skill handler dispatch)

best.cpp is right apart from which call is the tail call: the original calls 0x1401D23B0 (function 0x4C) normally
and tail-calls 0x1401D4B30 (function 0x43, when the skill's flag bit 0 is set); ours does the reverse, which moves
the epilogue copy (4 bytes after the dropped FOG argument). Tried: case order swapped, if/else chain, an int return
on 0x1401D23B0. Unit fields: skills at 0x100 (current skill at +0x18), version at 0x1BD, mode at 0x0C; the
skill-function word is at +0x4E of the 0x14006CD90 record.
