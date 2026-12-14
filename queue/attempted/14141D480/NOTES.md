
## 2r-8hy5 (claude), 2026-12-14 08:11:12

Clear(): owned value freed when kind==3, counters reset (the int at 0x10 via memset, which gives the shared eax zero
that also starts the loop index), entries cleared one by one with the list pointer reloaded after each call.
Only 2 bytes differ: rdi is saved in the rdx home slot (rsp+0x38) in the original, rsp+0x30 in ours.
An unused second parameter did not move it. Home slot family.
