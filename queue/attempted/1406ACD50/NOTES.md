
## 2r-l8q4 (claude), 2026-12-16 15:03:42

Parked: the original keeps the first getter's result in r10 across the call to 0x1401891A0 (that callee is known not to touch r10). See MATCHING_LESSONS 'A value kept in r10/r11 across a call'.
