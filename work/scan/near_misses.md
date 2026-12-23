# Near misses (Round 15)

A target is added when its best compiled candidate reaches a size gap of 2 bytes or closer. These are not released.

| Target | Seed VA | Best bytes | Ins | Size gap | Last differing pair | Note |
|---|---|---:|---:|---:|---|---|
| 140EB95D0 | 140AB8EF0 | 64 vs 64 | 18 vs 18 | 0 B | target `mov r11d, r8d` vs cand `mov qword ptr [rsp + 8], rbx` (line 1 +0x0) | Size gap 0 comes from the same-size matched seed copy; body differs from line 1; do not release. |
| 140EBF670 | 140EBF6C0 | 65 vs 65 | 19 vs 19 | 0 B | target `mov edx, edx` vs cand `mov r9d, edx` (line 8 +0x17) | Round 19 best; size and instruction count equal; body differs; not released. |
| 140954B80 | 140954BF0 | 109 vs 109 | 30 vs 30 | 0 B | none (EQUAL, zero differing lines) | Round 19 EQUAL; submitted; not released. |
| 140EBABD0 | 141121520 | 119 vs 119 | 35 vs 34 | 0 B | target `mov r10d, edx` vs cand `mov qword ptr [rsp + 8], rbx` (line 1 +0x0) | Size gap 0 comes from the same-size matched seed copy; body differs from line 1; do not release. |
| 140EB9CA0 | 14006A120 | 124 vs 124 | 28 vs 35 | 0 B | target `mov r11d, edx` vs cand `mov qword ptr [rsp + 8], rbx` (line 1 +0x0) | Size gap 0 comes from the same-size matched seed copy; body differs from line 1; do not release. |

## 1403B0DD0 — do not retry today

- Verifier release reason: source audit held `modern3AECE0 initialized-byteR9` (dropped third argument setup of 0x00000001403AECE0 is not in build/ltcg_dropped_args.json).
- Leave 1403B0DD0 alone for the rest of 2026-12-23; do not claim or retry it.
