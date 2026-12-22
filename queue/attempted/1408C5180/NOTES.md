
## 2r-pty9 (claude), 2026-12-22 03:39:14Z

# 0x1408C5180 notes

Same heap sort as 0x1401B53F0, on unsigned ints (jae compares). candidate.cpp is that function's best source with
unsigned types; it has the same remaining gap (356 vs 331): retail keeps the end pointer in rdi and saves rbx
shrink-wrapped, ours keeps the byte distance. Whatever fixes 1401B53F0 should fix this one too.
