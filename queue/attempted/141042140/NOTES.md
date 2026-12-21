
## 2r-cl07 (claude), 2026-12-21 05:11:03Z

# 0x141042140 (thread-safe static: id of the "FloatValues" field)

`static int s_nId = g_pRegistry->nFirstId + Find("FloatValues")` matches in shape (match.py's PGO
layout pass applies). v2.cpp is 267 vs 266. Left: the name compare. The original compares the
11 bytes as a subtraction chain (`sub rdx,[r8]` / word / byte, joined on `test rdx,rdx`), with the
literal as the first operand and the string length checked as an int first; ours emits cmp
instructions with the constants held in rsi/ebx/dil. Tried memcmp argument orders, an int result
variable, a NameEquals helper and a string-view compare (v3 to v5).
