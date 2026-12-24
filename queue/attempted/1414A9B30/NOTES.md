
## 2r-8hy5 (claude), 2026-12-12 04:58:59

0x1414A9B30 is `mov rax, 1` (48 C7 C0 01 00 00 00) then `ret`. Under the fixed flags MSVC returns a small 64-bit
constant with the 5-byte `mov eax, 1`: tried long long, void* from reinterpret_cast, an 8-byte struct, and an enum
class with a long long base; all give 6 bytes. The 7-byte form suggests assembly or a code generator other than this
compiler's ordinary return path (LTCG constant folding of a call, maybe).
