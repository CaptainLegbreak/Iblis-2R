# 0x140326CD0

The stream's `operator<<(const char*)`: a non-null string goes to 0x140326C60 with its length (tail call), a null one writes "(null)" (6 bytes). Link-time code generation inlined 0x140326C60 only for the constant "(null)" write, so this unit keeps an inline copy of its body for that path and calls the real function for the other. The length is the inline `if (*p) return strlen(p); return 0;` helper with `#pragma intrinsic(strlen)`, which gives the `mov r8,-1` scan loop and the separate `xor r8d,r8d` tail. Stream types are 0x140326C60's, so the virtual-base offset reads match.
