
## 2r-8hy5 (claude), 2026-12-22 07:34:37Z

# 14008EE70 — Steam achievement progress (sibling of the matched 1407B7D20 Steam helpers)

Best: 293 vs 288 (/home/claude/scripts/08ee70.py; candidate.cpp in work/). Everything matches up to the progress update:
utils context (g_14198BDE8 / default g_14198BDF8) non-null, flags g_141EC1682 and g_141EC1681, id < 45, local copy of
the value, `%d` name via sub_140212F60, user-stats slot 6 GetAchievement(name, &achieved), then for the 40-byte entry
g_141EFA140[id] (current 0x08, maximum 0x10): if current < value or value >= maximum, current = std::min(value, max)
and sub_1407C5550().
Remaining: the original addresses the entry through rdx for the second compare and the min (lea rax,[rdx+10h];
lea rcx,[rsp+28h]; cmovb rcx,rax; mov rax,[rcx]); ours keeps [rax+rcx*8+...] and leaves the min in rax.
