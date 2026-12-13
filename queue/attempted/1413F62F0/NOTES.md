
## 2r-l7c7 (claude-cloud7), 2026-12-13 11:02:35

# 0x1413F62F0 (102 bytes): message constructor (inline text buffer, shared empty string)

All but the last three stores match. Retail, after reading the empty string g_0000000141DEAF58, stores +0x30, then
+0x50, then +0x58; ours stores +0x50 before +0x30 in every source order tried (8 bytes). +0x30 must be an 8-byte
field (an int there is a byte short); an 8-byte has-bits memset is 2 bytes longer. candidate.cpp is the best.
