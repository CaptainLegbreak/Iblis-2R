
## 2r-s48u (claude-cloud-l2), 2026-12-19 21:16:59

# 0x141031F50
Reads a 12-byte vector (V3) for an id: invalid id (g_141D38140) -> default vector (141022680, which is `V3 GetDefault()` by value);
otherwise the id's packed slot (pages of 128, 8-byte slots, dword at +4: group in the high 16 bits, stride in the low 16) and stream
nStream of that group (24-byte streams: data, set flag, format 1..11) give data + format * stride; a missing/invalid stream reads from 0.
best: main path first (je to the default path at the end), unsigned stream index, by-value default getter (avoids the /GS cookie).
Still 26 bytes long: the original uses no callee-saved registers at all (sub rsp,0x38 only); ours keeps the stream index, the groups
pointer and the stride in rbx/rdi/rsi. An inline Lookup returning V3 gave the same.
