
## 2r-8hy5 (claude), 2026-12-12 05:00:53

The original stores constants with the size-favouring forms `or dword ptr [m], -1` and `and dword ptr [m], 0`.
Under the fixed /O2 flags MSVC writes `mov dword ptr [m], imm32` for the same source, so this is most likely
Microsoft runtime or other library code built with /O1 (the address sits in the runtime's range near
_Init_thread_header 0x1414DFC8C). Worth an identity check by library_identity.py.
