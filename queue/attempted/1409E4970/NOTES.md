
## 2r-uct3 (claude), 2026-12-13 00:41:41

# 0x1409E4970

Gets a string through 0x1409EE600(p1, p2, &text); on success copies it into a buffer of nSize bytes (stops at nSize-1 or the terminator), always terminates, and returns the status.

Blocked on register choice. The original keeps the status in edx (mov edx,eax right after the call, mov eax,edx at the end) and uses eax for the copied byte with rcx as the source-minus-dest offset. Our forms keep the status in eax and use ecx/rdx for the loop (2 bytes shorter). Tried early return, single return, a for loop with a char temp, unsigned status, and taking the address of a typed text pointer. Best is candidate.cpp.
