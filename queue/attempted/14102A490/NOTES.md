
## 2r-8hy5 (claude), 2026-12-14 13:17:18

14102A490: same shape as 140F54A60 with a 0x10-byte element whose reference sits at +0: shrink to zero, dropping
each element's reference (xadd -1; on 1 virtual dtor with flag 0, then g_141DE7278 or sub_1407E3030).
Open: the original copies the size into eax and negates r8d in place (neg r8d; movsxd rsi, r8d); ours negates a copy
and reloads r8d. Tried long long and int deltas, up-counting int loops and a pointer-add form. Register allocation family.
