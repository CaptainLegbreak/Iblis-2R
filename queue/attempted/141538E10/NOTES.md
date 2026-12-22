
## 2r-7a4c (claude), 2026-12-22 04:55:06Z

# 141538E10 (run-time loaded entry caller)

Still only the missing-entry exit: the original sets eax (0xBAD0000C) before restoring rbx, ours restores rbx first.
Tried this time: the found case written first inside the if (this flips the branch layout, so the error exit moves to the end, and the order stays rbx first), a result local preset to 0xBAD0000C, and an assignment inside the condition. None changed the epilogue order.
