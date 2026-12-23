
## 2r-8osc (claude), 2026-12-23 19:54:23Z

Inserts an item into a scrolling list. Right size, 13 instructions off: (1) the test for a shown item, as in 0x1406B07B0; (2) the original
saves r12 but never uses it and compares with [rcx+1F0h] directly, ours keeps `lea r12,[rcx+1F0h]`; (3) the original keeps the new
rectangle's address in rbx (`lea rbx,[rsp+20h]; movups xmm0,[rbx]`), ours reads [rsp+20h]. Solve 0x1406B07B0's test first.
