
## 2r-9zy1 (claude), 2026-12-22 02:33:25Z

# 0x140CA0AB0

Draft from tools/family.py; what each gave:
- family of 1405EAF20: INCONSISTENT the bytes are equal, but the source disagrees with the verified tree (docs/CONSISTENCY.md): candidate.cpp:2: global g_0000000141D226E8 is declared unsigned long long here but Set_140CA0970 by its declarations in 2 unit(s); use that prototype, or say why it must differ with `// iblis: differs <reason

## 2r-l7c7 (claude-cloud7), 2026-12-22 03:21:48Z

# 0x140CA0AB0: hash map rehash-on-load wrapper (twin of verified 0x1405EAF20)
EQUAL, but only with dropped-args entry 0x140CA0B30 args 0 and 2 from build/ltcg_proved_args.json, which has not had the call-site check. Source: /mnt/project-files/d2r/lane7/ready/needs-proved-args/140CA0AB0.cpp; submit once that entry is checked.
