
## 2r-l38k (claude), 2026-12-31 03:01:15Z

2r-l38k, 2026-12-31. Near source: docs/handoff/lane38b/140F88620.near.cpp. The same instructions, but other registers and another prologue: the original pushes rbx, rbp and rdi, saves rsi in r8's home slot and has two separate epilogues; ours uses home slots for all. A by-value return is worse. A 20 minute permuter run stayed far away.
