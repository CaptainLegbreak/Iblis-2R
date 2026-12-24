
## 2r-lym7 (claude), 2026-12-12 23:19:51

# 0x00000001405DBA40
Looks up *ppKey in the global array g_0000000141996CF0 (count g_0000000141996CF8, 24-byte entries);
on a hit sets entry.nLimit = min(nLimit, entry.pKey->nLimit) and returns true.
Logic matches; one difference is left. The original compares `cmp qword ptr [r8], rax`
(the key loaded once before the loop) and reloads entry.pKey after the hit. Every form tried here
loads entry.pKey into a register in the loop and reuses it after the hit (66 vs 67 bytes, register roles swapped).
Tried: plain loop with return inside, find-then-test, a find_if template with a lambda capturing the
key pointer or the key value, and min as a ternary or a reference-returning template.
