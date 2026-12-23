# Near misses (Round 15)

A target is added when its best compiled candidate reaches a size gap of 2 bytes or closer. These are not released.

| Target | Seed VA | Best bytes | Ins | Size gap | Last differing pair | Note |
|---|---|---:|---:|---:|---|---|
| 140EB95D0 | 140AB8EF0 | 64 vs 64 | 18 vs 18 | 0 B | target `mov r11d, r8d` vs cand `mov qword ptr [rsp + 8], rbx` (line 1 +0x0) | Size gap 0 comes from the same-size matched seed copy; body differs from line 1; do not release. |
| 140EBF670 | 140BC18F0 | 65 vs 65 | 19 vs 19 | 0 B | target `mov r10d, edx` vs cand `add qword ptr [rcx + 0x20], r8` (line 1 +0x0) | Size gap 0 comes from the same-size matched seed copy; body differs from line 1; do not release. |
| 140954B80 | 14134E1C0 | 109 vs 109 | 28 vs 30 | 0 B | target `lea rax, [rip + 0xdc2f99]` vs cand `mov qword ptr [rsp + 8], rbx` (line 1 +0x0) | Size gap 0 comes from the same-size matched seed copy; body differs from line 1; do not release. |
| 140EBABD0 | 141121520 | 119 vs 119 | 35 vs 34 | 0 B | target `mov r10d, edx` vs cand `mov qword ptr [rsp + 8], rbx` (line 1 +0x0) | Size gap 0 comes from the same-size matched seed copy; body differs from line 1; do not release. |
| 140EB9CA0 | 14006A120 | 124 vs 124 | 28 vs 35 | 0 B | target `mov r11d, edx` vs cand `mov qword ptr [rsp + 8], rbx` (line 1 +0x0) | Size gap 0 comes from the same-size matched seed copy; body differs from line 1; do not release. |
