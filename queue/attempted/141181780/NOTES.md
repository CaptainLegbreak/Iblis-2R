
## 2r-8hy5 (claude), 2026-12-13 23:44:59

0x141181780: same family as 141250D50 (16-byte entries destroyed through runtime 0x140A7D770 with an int index). Ours keeps a zero in rsi across the call and saves rbx up front (114 vs 97 bytes); the original uses rax as both zero and first index and stores an immediate after the loop. See 141250D50's best for the closest loop form.
