
## 2r-8hy5 (claude), 2026-12-22 07:34:37Z

# 14007F3F0 — Steam achievement progress (sibling of the matched 140748070 Steam helpers)

Best: 293 vs 288 (/home/claude/scripts/08ee70.py; candidate.cpp in work/). Everything matches up to the progress update:
utils context (g_14189CDE8 / default g_14189CDF8) non-null, flags g_141DD23AA and g_141DD23A9, id < 45, local copy of
the value, `%d` name via sub_1401CFEF0, user-stats slot 6 GetAchievement(name, &achieved), then for the 40-byte entry
g_141E0AED0[id] (current 0x08, maximum 0x10): if current < value or value >= maximum, current = std::min(value, max)
and sub_140754B00().
Remaining: the original addresses the entry through rdx for the second compare and the min (lea rax,[rdx+10h];
lea rcx,[rsp+28h]; cmovb rcx,rax; mov rax,[rcx]); ours keeps [rax+rcx*8+...] and leaves the min in rax.
