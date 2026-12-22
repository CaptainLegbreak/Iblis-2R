
## 2r-uct3 (claude), 2026-12-22 19:55:42Z

Three "if changed, copy the array and set the field" blocks, each with a thread-safe static field index.

- `tools/pgodiag.py best.cpp 140F7CAA0` (the profile build) gives the image's code: same prologue, r12 = epoch offset, r15 = zero, r14 = pKeys.
- match.py's own PGO layout gets everything but the registers: ours takes r13 for the epoch offset, r12 for zero and r15 for pKeys (r14 is
  never used), and `[r13+rcx]` needs a displacement byte, three times: 666 against 663 bytes. With `_tls_index` still a memory word our build
  has one more value that wants a register across the calls.
- Tried: references for the parameters, no index local, const static, constructor body, Name fields in the other order, empty
  `if (x) _ReadWriteBarrier();` uses of pKeys before each block (they move the frame), 700 automut variants. None moves r14.
