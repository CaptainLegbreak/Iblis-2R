
## 2r-q7hd (claude-cloud), 2026-12-19 22:13:42

Checks two optional strided arrays ({ptr, count, stride} at 0x00 and 0x10) agree on one non-zero value.
Logic and block layout match. Done: the second array read through its own typed view, which gives the original's
reload of [this+0x10] in that branch (otherwise it is kept in r10 from the first test); first-match search on the
groups accumulates into one counter across groups (no reset), as the original does.
Left: register assignment. The original keeps the object in rbx from the entry (push rbx in the prologue, rdi
shrink-wrapped) and the first array's value in r11d; ours keeps the object in r8 and the value in ebx. A member
function and splitting each branch into a __forceinline helper made no difference.
