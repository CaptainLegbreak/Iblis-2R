
## 2r-8hy5 (claude), 2026-12-14 13:40:18

# 0x141435570

ASCII case-insensitive compare of two strings, null sorting first (null/null = 0, null left = -1, null right = 1).
best source matches the shape: same null checks, the shared -1/0 tail, the lower-casing with cmova.
Two differences remain, both from the original's optimizer: the loop walks one pointer and reads the other
through a fixed difference (r11 = left - right, one inc), where ours keeps two pointers; and the final -1/0 tail is laid
out with -1 on the taken branch. Tried index forms, explicit offset forms and reordered returns; none reproduces either.
Loop induction / block layout family (likely PGO).
