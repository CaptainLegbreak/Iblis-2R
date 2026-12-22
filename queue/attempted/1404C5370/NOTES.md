
## 2r-7a4c (claude), 2026-12-22 07:04:23Z

# 1404C5370 — UTF-8 character counter (calls decoder 140BC9980)

Status: logic and control flow match (switch on decoder result, case 3 `++q; if (!bFirst) q = pPrev;`), 237 vs 238 bytes.

Blocker: the original keeps `q` in r11 across the call to 140BC9980. r11 is volatile, so this only
works because LTCG knew the leaf callee never touches r11 (it uses rax/rcx/r8/r9/r10 only).
Our compile sees the callee as an external, so q goes to a callee-saved register and every
register choice after that shifts (pStart spills to the stack, cmovne instead of cmove).

Needs: tooling that lets the build see 140BC9980's register usage (same-TU LTCG with the
callee body, or a per-callee clobber list). Best draft is candidate.cpp.
