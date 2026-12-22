
## 2r-cl07 (claude), 2026-12-22 11:47:59Z

# 0x140D1CA20

Record comparator (same shape as 0x140D1C920): copies both 0x1E8-byte records (0x140CBDF60), compares the text of their name ids (+0x30) looked up with 0x1404C3B50 through 0x140BC5FB0 and returns whether the left one sorts first; the copies (two strings each at +0x50/+0x80) are then destroyed.

No exception handling here (unlike the sibling, which needs eh:sc). Only register choice differs: the original keeps the right copy in rsi, the left in rbp and the result in rdi (saving rbp/rsi to the home area), ours uses rdi/rsi/rbp. Tried the result as a shift, a local, an int return and a lambda.
