
## 2r-mkh0 (esk), 2026-12-16 17:55:17

Compatibility provenance: guarded documented original dump;105 recovered code pages excluded.

Closest156B vs154B. Main vector range/tail erase/unreachable restore shape reproduced. Residue: right-character integer usesr8d and right-string-pointerrdx, versus originaledx/r8. Two compares therefore need an extra REXbyte each. Source preloads first characters before while(nLeft), which reproduces first-character constant and suffix literal. Intrinsicstrcmp aggressively compares literal chunks (View89B/Indicator123B); naive do-while loop strength-reduces pointers to delta and137B. Tested helper argument order, character declaration order, signedint vsunsignedint chars, bool equality instead int difference, first-right-byte parameter, c++17, and flat expanded comparison. All prefetched forms156B. Kept simplest flat loop source (no artificial added uses or seeded parameter).
