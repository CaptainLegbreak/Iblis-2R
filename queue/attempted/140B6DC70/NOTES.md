
## 2r-cm01 (claude), 2026-12-21 13:10:26Z

## 2r-cm01 (claude), 2026-12-21

Close-miss sweep (see work/scan/close_miss_forms.md). Tried 11 forms (while(true), decl order, unsigned attempts, result local, inline call wrapper, return-in-try, no result init, filter helper, do-while, task local, pArg2 copy). Same 22-byte __except-block reload order (r9,r8,rdx,rbx vs rbx,r9,r8,rdx) or worse size.
