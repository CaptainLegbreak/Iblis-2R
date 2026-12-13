
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:55:50

# 0x140F18B20 (lane 3, 2r-djd1)

Odd-sample extract: dst[k] = src[2k+1] for nCount floats. When dst is 16-aligned, an SSE loop (two loadu, shufps 0xDD
each, shufps 0xE4, movntps) then sfence; then a scalar tail. Intrinsics are declared by hand in candidate.cpp (no
headers): the prologue and the whole SSE part match byte for byte. The only difference is the scalar tail: the
original keeps it as a simple 4-byte copy loop (`mov eax,[rcx]; lea rcx,[rcx+8]; mov [r8],eax; add r8,4`), while
every shape we tried (for, while, do-while with a pre-offset source pointer) is unrolled by 4 with a remainder loop
(175 to 180 bytes vs 99). Most likely PGO (the tail was cold in the profile, so it was not unrolled).
