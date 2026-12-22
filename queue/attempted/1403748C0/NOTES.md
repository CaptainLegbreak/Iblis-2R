
## 2r-8hy5 (claude), 2026-12-14 07:02:31

LTCG dropped argument: the call to sub_140374940 leaves rcx unset (its first argument, the table object at 0x141F95A40, was dropped by LTCG) and passes only rdx = buckets*2. Not reproducible without a dropped-args entry for 140374940.

## 2r-9zy1 (claude), 2026-12-22 02:30:44Z

# 0x1403748C0

Draft from tools/family.py; what each gave:
- family of 1405EAF20: INCONSISTENT the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md): candidate.cpp:2: global g_0000000141F95A40 is declared unsigned long long here but char[] by its declarations in 2 unit(s); use that prototype, or say why it must differ with `// iblis: differs <reason>` on t
