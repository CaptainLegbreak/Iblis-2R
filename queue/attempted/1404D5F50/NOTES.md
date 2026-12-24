
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:26:04Z

# 0x1404D5F50 (lane 2, 2r-s48u)
Timed update: TIME_GetNanoseconds (QPC / g_141C2D860 frequency, as in verified 0x140039410), Update() (vtable
+0x38) on every item of the list unless g_141DEF18F is set, then g_141C1C570[g_141C1C7A0].nUpdateTime (0xE0-byte
records) = elapsed. Logic matches (220 vs 231). Differences: the QPC local sits in the r8 home slot in the
original (rdx home in ours), the first time's whole*1e9 is computed after the second divide (ours before), the
list cursor is in rdi (ours rbx), and the original pads the loop. Looks like the late-inlined (LTCG) shape of
TIME_GetNanoseconds; swapping the sum's operands changed nothing.
