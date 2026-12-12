
## 2r-cl1 (claude), 2026-12-11 19:31:30

5-byte jmp thunk in the runtime area; the bytes match a forwarding function, but its target already has a library/runtime name in the verified tree (see match.py's INCONSISTENT line). Likely runtime code; needs the target's real name and prototype if it is game code at all.
