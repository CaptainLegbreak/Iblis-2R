
## 2r-7a4c (claude), 2026-12-22 09:22:09Z

# 140162570 Input::GetDirection(player) -> {x, y} from four key checks (static Init guard)

best.cpp (candidate.cpp) is the natural source: zero the result, `static Init s_tInit;` (ctor calls 1401619A0 and atexit(1415B0A60), as in verified 0x1402244C0), then keys 4/8 set x to -1/+1 and keys 1/2 set y to +1/-1 via 1400D4F00(g_141F892A0, player, key).
Blocker is in tools/pgo.py: it folds `mov ecx,[_tls_index]` only when the slot read `mov rcx,[rax+rcx*8]` is within 4 instructions. Here the compiler puts the zero store, the out-pointer copy and the epoch offset in between (the slot read is 7 instructions later), so the fold is skipped: "moved the static guard's initialiser inline" only, 258 vs 251 bytes, and the 7-byte difference is exactly the unfolded TLS read.
Declaring the static before zeroing the result lets pgo.py fold (249 vs 251) but puts the zero store after the guard, unlike the original. Widening the window in pgo.py (or letting tlssched run first) should make best.cpp EQUAL.
