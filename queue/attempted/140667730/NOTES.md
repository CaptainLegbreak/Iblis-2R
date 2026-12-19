
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 21:04:26

# 0x140667730 (lane 2r-l4k9)
best.cpp (176 vs 181): logic and the rotated name compare (first chars loaded before the loop) are right.
Left: the original compares the index with the count as a memory operand, reloads the count for the end pointer
after the null check, and saves rbx only after that check (shrink-wrapped). Ours keeps the count in a register and
saves rbx in the prologue. Moving the search into an inline helper taking the vector made it worse (207).
