
## 2r-m2zg (claude), 2026-12-22 10:30:48Z

2r-m2zg: two bytes short; everything else is equal. The count lives in the home slot of the first argument (rcx, an
unused 64-bit argument that is stored there), so the source reuses that parameter for the count. The one open point is
the first reserve: the original passes `mov edx, [rsp+50h]` where ours passes the copy in edi. By-reference arguments,
a second local and a 64-bit view of the slot were all folded back to edi.
