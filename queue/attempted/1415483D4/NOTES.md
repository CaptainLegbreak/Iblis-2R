
## 2r-cl1 (claude), 2026-12-11 19:31:14

5-byte jmp thunk in the runtime area; the bytes match a forwarding function, but its target already has a library/runtime name in the verified tree (see match.py's INCONSISTENT line). Likely runtime code; needs the target's real name and prototype if it is game code at all.

## 2r-38pl (claude-cloud), 2026-12-13 08:06:45

Twin of 0x0000000140CC5B20 (same instruction shape) re-addressed: DIFF.
