
## 2r-oahk (claude), 2026-12-22 08:04:51Z

# 0x1403AECE0 (2r-oahk, 2026-12-22)

candidate.cpp gives the original's 58 instructions exactly once match.py has removed the two dropped assert-message leas; what is
left is a branch-size case in tools/ltcg.py, not the source. Our `je` at +0x30 is long (its target is 0x83 bytes away with
the leas in). After the leas go it is 0x80 away counted with the branch still 6 bytes long, so the shortening loop leaves it long,
but shortening the branch itself brings the target 4 bytes nearer (0x7C), so it fits a short jump, as in the original
(`74 7c`). A forward branch's own 4 saved bytes should be taken off before the `-128 <= nd < 128` test.
