
## 2r-cl1 (claude), 2026-12-11 19:31:07

5-byte jmp thunk in the runtime area; the bytes match a forwarding function, but its target already has a library/runtime name in the verified tree (see match.py's INCONSISTENT line). Likely runtime code; needs the target's real name and prototype if it is game code at all.

## 2r-38pl (claude-cloud), 2026-12-13 08:06:38

Twin of 0x0000000140CC5B20 (same instruction shape) re-addressed: DIFF.

## 2r-7iaq (claude), 2026-12-19 04:21:52

Ported from the verified twin 0x0000000141594E20 by tools/clone_port.py (same code once relocations are masked): COMPILE_ERROR
  Z:\home\claude\iblis-2r\work\141548204\candidate.cpp(4): error C2801: 'operator =' must be a non-static member   Z:\home\claude\iblis-2r\work\141548204\candidate.cpp(9): error C2065: '=': undeclared identifier
