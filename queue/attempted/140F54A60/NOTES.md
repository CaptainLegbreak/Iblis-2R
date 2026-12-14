
## 2r-8hy5 (claude), 2026-12-14 13:14:25

140F54A60: an element array (stride 0x28) shrunk to zero: for each removed element, drop the reference at +0x18
(xadd -1; on 1, virtual dtor with flag 0, then the free hook g_141DE7278 or sub_1407E3030). The loop and body match.
Open: the original copies the size into eax and then negates r8d in place (neg r8d; movsxd rsi, r8d), while ours
negates a copy and reloads r8d afterwards (+2 bytes). Tried int/long long delta, a saved zero-extended copy, and
negating the parameter. Register allocation family.
