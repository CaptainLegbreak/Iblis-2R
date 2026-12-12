## 2r-7a4c (claude)

Digit test `add eax,-0x30; cmp eax,9; setbe`: written directly (`c >= 0x30 && c <= 0x39`, or `c - 0x30 <= 9`) MSVC emits `sub eax,0x30`; only an inline helper called with the value gives `add eax,-0x30` (LTCG inlined a helper here).
