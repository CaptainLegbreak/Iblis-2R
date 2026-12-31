
## 2r-l26c (claude), 2026-12-23 20:32:23Z

## 2r-l26c, Dec 23
Equal except for the unused fourth argument of 0x140320CD0 (r9; the callee writes r9 before it reads it, both callers leave it alone; asked in
docs/handoff/verifier-requests.md). Our zero there swaps `mov rdx, rdi` and `mov rcx, rbx`, also with the stand-in numbers, because the instruction takes a slot
in the scheduler. Needs a rule for a call written without the argument whose later argument is on the stack (tools branch lane24-left-out refuses that case today).
The three separate calls, one in each branch, are right: MSVC merges them, and only that keeps the class id 32-bit and rbx/rdi in place.

## 2r-l41k (claude), 2026-12-31 02:31:36Z

2r-l41k, Dec 31: 2 bytes off. Three calls of a forced-inline Drop(pGame, pUnit, place, class id) merge into the original's one call.
What is left is the order of two register moves before the call of 0x140320CD0: the original sets rdx and then rcx, ours rcx and then rdx.
The callee's fourth argument is dropped by the link; with 0 for it, and with it left out, the order stays. Its real value isn't known,
and no other value was put there. Tried: references and rvalues for Drop's parameters, a named result, one call after three branches
(that makes the class id a word), and 50 seconds of the walker.
