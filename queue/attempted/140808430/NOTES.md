
## 2r-uct3 (claude), 2026-12-13 00:05:34

Random range from a 624-entry state table (Mersenne-style, no tempering): read nIndex at +0x10, regenerate through 0x1408088E0 when it reaches 0x270, then nMin + value % (nMax - nMin + 1).
Logic matches; the original keeps the state pointer and next index in r8 to r11 across the regenerate call (whole-program register allocation), so ours saves rsi/rdi and is 96 bytes against 77. Not reproducible with this compiler setup.
