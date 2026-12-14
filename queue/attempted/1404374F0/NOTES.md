
## 2r-8hy5 (claude), 2026-12-14 15:34:17

# 0x1404374F0
Quest check for event 254 (assert on the flags pointer, GetPlayerData then sub_14032D450('bbb ', difficulty)).
The original tests `byte [0x22] & 1` and `byte [0x23] & 0x80` as two separate tests. MSVC here turns the
0x80 byte test into `cmp byte, 0 / jl`, merges dword or word fields into one test (0x80010000 / 0x8001), and
bitfields give the same cmp. Likely two inlined flag helpers kept apart under LTCG. Released as LTCG.
