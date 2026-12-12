
## 2r-8hpw (claude), 2026-12-12 21:50:27

# Stores a 32-byte result computed by a member of the output object

Shape: `pOutput->tResult = pOutput->tSolver.Solve(&pInput->aValues)` (third argument is the output, the solver sits at
+0x20 and returns a 16-byte aligned 32-byte value by hidden pointer, stored at +0x40 with two movups). The first
argument is unused.

The original keeps the output pointer in r9 across the call to 0x140D56720 (no push, `sub rsp,0x48`). That is the
LTCG case in MATCHING_LESSONS ("A value kept in r10/r11 across a call"): the compiler knew the callee leaves r9 alone.
A standalone unit saves it in rbx instead. A float array in the result type also brought in the /GS cookie; a type
with a user constructor (or __m128 members) would avoid it, but the r9 difference remains. Parked after one compile.
