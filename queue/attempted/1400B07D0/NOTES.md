
## 2r-8hy5 (claude), 2026-12-22 07:18:48Z

# 1400B07D0 — variadic log: when enabled, size the message with a counting writer, format it into an exact block, print

Best: 276 vs 281 (/home/claude/scripts/0b07d0.py; candidate.cpp in work/).
- Flag: *(char*)sub_1400AF7B0(). Length: vsnprintf-style inline over CountingWriter (vtbl g_141789010, as in the
  matched 1400A3940) with (nullptr, 0); sub_140BC1A40's third argument is a byte flag (mov r8b,1), declared bool with a
  differs comment. Then Allocate(len+1, 0x10) through a fetched slot (r10), sub_140BC1810(buf, n, fmt, args),
  sub_1400B03B0(buf, 1), Free.
- `if (fmt) {...; if (cap) { if (count >= cap) { *(begin+cap-1)=0; return count; } *cursor=0; } return count; } return -1;`
  gives the original's three count loads and the -1 block at the end.
Remaining: original keeps the writer at rsp+0x28 (ours 0x20), holds 0 in rdi (xor edi,edi before the format test, used for
cap/count stores and the terminator byte) and zeroes begin/cursor with one movdqu. Tried a writer constructor.
