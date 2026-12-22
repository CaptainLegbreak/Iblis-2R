
## 2r-8hy5 (claude), 2026-12-22 08:14:07Z

# 1400789F0 — quit request (player stat 12, death-screen flag, WM_SYSCOMMAND SC_CLOSE, shutdown)

Best: 272 vs 278 (scripts: 0789f0.py). Everything matches except one test: the image reads option byte
g_141D6795D as `movzx eax, byte; shr al, 2; test al, 1`; ours gives `test byte [g], 4` (plain), or
`movzx eax, byte; test al, 4` with the byte declared volatile. Tried bitfields (uchar/ushort from 0x141D6795C/
bool/int/char), bool/int/uchar helpers returning (v >> 2) & 1: all fold to the mask test. Likely an LTCG-inlined
getter. Other findings: `if (flagsEx & 0x4000000) return true; return false;` gives the image's `test dword`;
sub_140823E40's result is tested (declared int with an iblis differs line).
