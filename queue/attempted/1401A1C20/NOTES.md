
## 2r-l7c7 (claude-cloud7), 2026-12-21 23:18:35Z

# 0x1401A1C20 (2r-l7c7, 2026-12-21)

Stick-to-buttons update: time in ns (QueryPerformanceCounter and the frequency getter at 0x141C2D860, same formula as verified 0x14003F010); x,y = 0 when bReset, else the stick value, and when both |x| and |y| are under 0.5 the wait-for-center flag at +0x28 is cleared; while the flag is set x,y = 0. Then for every binding in the hash map at +0x08 (count) / +0x10 (bucket array of node chains: next, int direction, button): pressed = y>=0.5 / -y>=0.5 / -x>=0.5 / x>=0.5 for directions 0-3 (others skipped); press: if not down, vtable slot 3 and press time = now; release: if down, slot 4, press time = 0, +0x20 = +0x49; then down = pressed and slot 1(now). The mask constant is the float abs mask. candidate.cpp has all of it.

Left: 498 vs 553 bytes. The original keeps `this` in rbp and the time in rbx, applies the abs mask from memory twice, keeps x in xmm7 and y in xmm8, and keeps the `if (pNode)` test in the iterator's advance (the shared tail after each binding and the skipped directions). Ours folds that test (it knows the node is non-null), loads the mask once and uses rsi/r15. Range-for with begin/end/operator!= made no difference.
