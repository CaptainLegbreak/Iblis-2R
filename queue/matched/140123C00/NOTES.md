# 0x140123C00 (2r-l31k, 2026-12-23)

Client homing-missile retarget check. Inlined: an owner alive test (player modes 0/17, monster 0/12, else secondaryFlags
0x4000000), a town-level switch (levels 1, 40, 75, 103, 109 through room +0x18 -> +0x90 -> +0x1F8), the missile flags
getter at MissileData +0x30, the current frame (`ceilf(flCurrentFrame / 40.0f)`) and the X/Y switches. The search record
is 0x1401D53E0's with both keys -1.

What settled the last 4 bytes: the `nFlags & 1` case and the rest of the function are an if/else with one shared
`return 0;` at the end, and the null-path case falls out of the if to it (`if (pPath) { ... }` with no return of its own).
Writing the null path as its own `return 0` made it share the current-frame block's return (a short jump, 4 bytes short).
Y is computed before X (locals in that order).
