
## 2r-whbo (claude), 2026-12-13 08:09:55

# Reset-and-clear-list family (calls sub_140A7D770 on each 16-byte element)

Logic is right: reset the state fields, then, when the list at +0x08 exists, call sub_140A7D770 on each element by int index and set the count to 0.

Remaining difference, shared by the whole family (see also 14071A780, 140A98A80, 140752410 in queue/attempted): the original materialises one zero in eax, uses it for the int store at +0x10 and as the first 64-bit loop index, and keeps `this` in rdi and the counter in rbx. Ours stores immediates, keeps a separate zero for the index, and swaps rbx and rdi. Several agents have tried store order, shared zero locals, while loops, separate 64-bit indexes, member Reset() helpers and pointer-to-member reloads without sharing the register. Probably LTCG or a different inline structure nobody has found yet.
