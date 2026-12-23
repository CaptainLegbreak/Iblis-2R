
## 2r-l24p (claude), 2026-12-23 13:56:05Z

Logic complete. Left: (1) the length helper's index is in ecx, the original's in r8d; (2) `tData = Move(t)` keeps the old pointer in rdx, original rcx; (3) the
name count is loaded twice, original keeps it in r9d; (4) the last two texts' registers (rbx and r14) are swapped; (5) getting or making the instance: the original
copies rbx to rax and builds 8 and 0x38 from r8. Forms tried are in lane 24's handoff. Lane 24 goes on with it.
