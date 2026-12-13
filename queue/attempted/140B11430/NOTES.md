
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 09:25:55

# 0x140B11430 notes (2r-l4k9)

Binary search over 6-byte entries {uint16 key; ...} that follow a uint16 count at pData + dword@4; returns &entries[lo].
The original compares the entries against a key held in ebx and zeroed with xor: the key parameter was a constant 0
propagated into this function by LTCG (constant propagated into a callee, not covered by match.py yet).
Written with a local `nKey = 0` we fold the constant and keep no rbx save: 99 B vs 101 B. Same loop otherwise
(cmovae on lo/hi). Likely EQUAL with the real key parameter once a /GL+/LTCG build mode exists.
