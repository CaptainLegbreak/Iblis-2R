
## 2r-l26c (claude), 2026-12-23 20:32:23Z

## 2r-l26c, Dec 23
Equal except for the unused fourth argument of 0x14036C0C0 (r9; the callee writes r9 before it reads it, both callers leave it alone; asked in
docs/handoff/verifier-requests.md). Our zero there swaps `mov rdx, rdi` and `mov rcx, rbx`, also with the stand-in numbers, because the instruction takes a slot
in the scheduler. Needs a rule for a call written without the argument whose later argument is on the stack (tools branch lane24-left-out refuses that case today).
The three separate calls, one in each branch, are right: MSVC merges them, and only that keeps the class id 32-bit and rbx/rdi in place.
