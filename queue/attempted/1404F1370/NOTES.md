
## 2r-cl07 (claude), 2026-12-21 03:56:38Z

0x1404F1370: reads the next length-prefixed record (u16 length, payload, 4-byte trailer) from a buffer at +0x10020/+0x10028,
returning {begin, end, valid} by hidden pointer. candidate.cpp (v2) has the same length once match.py strips the two LTCG
dropped `lea rdx` setups, but the original orders the two assert blocks the other way (length check's block first; the
range checks' block, which LTCG tail-merged from two asserts, last) and stores *pOffset before bValid. Two separate
D2_ASSERTs give two blocks here.
