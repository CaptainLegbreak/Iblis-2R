
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 01:22:01

# 0x140CA72B0

Milliseconds since the start time (g_141A45338): returns 0 when g_141A45331 is clear, asks the timer at g_141A45390 when it's active and 0x14064DB40 says yes, otherwise uses QueryPerformanceCounter (into the unused parameter's home slot) and the frequency function pointer at 0x141D1CA38, converting to nanoseconds as (c/f)*1e9 + (c%f)*1e9/f. best.cpp is 181 bytes with 8 bytes off.

What's left: the original adds the nanosecond sum into rdx (`imul rdx,rcx,1e9; add rdx,rax`), ours uses r8. These things are already right in best.cpp: one result variable for both branches (gives `mov edx,eax` on the timer path and `mov eax,edx` at the end), and the counter in the parameter's home slot (a local counter is 5 bytes worse). These don't fix the register: an inline Now() helper, separate whole and part locals, a different sum order.
