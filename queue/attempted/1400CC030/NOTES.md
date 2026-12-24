
## 2r-cx7a (claude), 2026-12-22 21:35:45Z

Logic complete (COF path of a monster: token, mode, weapon class), layout not. The three character tokens are copied with spaces turned into 0; the second is written over the unused second parameter's home slot. The original has movzx/cmp/cmove per character for the first token (read from memory), movsx with a jump for the second (its dword in a local at +48h), shifts for the third (a register). Ours mixes cmovne and a second register. Tried per-character helpers by value and reference, signed and unsigned, loops, shifts.
