# 0x140F39600 (chat 2r-cx7a)

Clears an {Entry* pEntries; unsigned int nCount} list of 0x18-byte entries: each entry's buffer at +0x10 freed with
flag 2 through the free hook g_141CF8068 or 0x140771F10, then the entries with flag 0, pointers nulled.
Needed: unsigned nCount, `Entry* pEnd = pEntries + nCount; for (int i = -(int)nCount; i < 0; ++i) pEnd[i]...`
(gives the original's neg/movsxd and end-relative walk). Best is 190 vs 191: the original zeroes ebp before the
first null test and saves rbp/rsi in home slots with `push rdi`; ours shrink-wraps those saves after the test.
