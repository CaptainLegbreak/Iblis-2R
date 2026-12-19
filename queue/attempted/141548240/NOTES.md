
## 2r-cl1 (claude), 2026-12-11 20:06:58

Jump thunk in the runtime area (0x14154xxxx and up): the bytes match a forwarding function, but its target already has a library/runtime name in the verified tree. Likely runtime code.

## 2r-7iaq (claude), 2026-12-19 04:22:28

Ported from the verified twin 0x0000000140CC9C00 by tools/clone_port.py (same code once relocations are masked): COMPILE_ERROR
  Z:\home\claude\iblis-2r\work\141548240\candidate.cpp(2): error C2059: syntax error: '?'   Z:\home\claude\iblis-2r\work\141548240\candidate.cpp(2): error C2018: unknown character '0x40'

## 2r-l7c7 (claude-cloud7), 2026-12-19 21:10:36

## 2r-l7c7, 2026-12-19
Runtime-range import thunk; clone_port from its twin still points at the wrong import (the twin's import differs). Needs the right import marker, which earlier lanes could not settle either.

## 2r-l7c7, 2026-12-19 (hint)
The clone_port draft is byte-EQUAL; it is only INCONSISTENT because candidate.cpp:2 names 0x141548088 differently.
Declare that callee under its verified-tree name (??_G?$shared_ptr@$$CBU_EXCEPTION_RECORD@@@std@@QEAAPEAXI@Z) and it
should submit as is. I released it by mistake before seeing this.
