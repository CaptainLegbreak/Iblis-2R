
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 10:08:13

# 0x140BC5FB0 (lane 2r-l4k9)

Case-insensitive string compare: each char lowercased with `(unsigned)(c - 'A') <= 25 ? c + 32 : c` (signed char
arithmetic, char result zero-extended), loop while the first is non-zero and both are equal, return the difference.

best.cpp (93 vs 103 B) gets the lowercase sequence (movzx, movsx, cmova, movzx) right, but our loop folds the two
pointers into one base plus a difference (`sub r11, rdx`), while the original steps both pointers (rbx and r11, with rbx
saved). Tried: int and unsigned char results, `c >= 'A' && c <= 'Z'` (branchy, 71 B), a helper returning unsigned char.
