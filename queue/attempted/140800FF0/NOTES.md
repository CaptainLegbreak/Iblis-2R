
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 22:30:34

# 0x140800FF0 notes (lane 2r-l4k9)

Sets a mode (1 to 5) and its offset (2, 1, 0, -1, -2; 0 otherwise) at 0x66D4/0x66D8, then 0x66DC = the offset
clamped to 0..2 and 0x66E0 = offset + 2 clamped to 0..2.
The original jump-threads the "negative gives 0" test into cases 4 and 5 but keeps std::min by reference for cases
1 to 3 (a stack temp holding 2 and a cmov on addresses), and reloads the offset for the second clamp. Our compiles fold
the min per case. Tried std::clamp written by hand, min by reference with a sign test, and max-of-min by reference.
