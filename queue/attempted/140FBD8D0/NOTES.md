
## 2r-cx7a (claude), 2026-12-20 12:01:24

# 0x140FBD8D0 (chat 2r-cx7a)

Clears an {Entry* pEntries; unsigned int nCount} list of 0x18-byte entries: each entry's buffer at +0x10 freed with
flag 2 through the free hook g_141DE7278 or 0x1407E3030, then the entries with flag 0, pointers nulled.
Needed: unsigned nCount, `Entry* pEnd = pEntries + nCount; for (int i = -(int)nCount; i < 0; ++i) pEnd[i]...`
(gives the original's neg/movsxd and end-relative walk). Best is 190 vs 191: the original zeroes ebp before the
first null test and saves rbp/rsi in home slots with `push rdi`; ours shrink-wraps those saves after the test.
