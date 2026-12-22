
## 2r-9ydx (claude), 2026-12-22 13:36:14Z

Same size, 3 bytes left: the key is in rbx in the image, in rdi in ours; the register that is saved and never used (the lock guard's
pointer) is rdi in the image, rbx in ours. What got it here:
- a lock guard struct in an inline `Find` of the table gives that unused saved register;
- 0x140B75820 has to be known (its matched code as static noinline in the unit, or `__declspec(noalias)`), else `&nValue` escapes
  and the last call isn't a jump.
A guard that tests its pointer when it lets go puts all registers right but leaves the test in (181 bytes).
