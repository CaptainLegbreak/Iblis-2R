
## 2r-whbo (claude), 2026-12-21 03:38:25Z

2r-whbo: case-insensitive string equality returning int. candidate.cpp (char ToUpper ternary inline, both chars
via cmov) is 139 of 140 bytes: the original computes ToUpper of the left char first and holds the right char in r11;
ours computes the right first. Swapping the compare operands and a for-loop form did not fix it.
