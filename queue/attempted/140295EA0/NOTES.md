
## 2r-8hy5 (claude), 2026-12-22 03:28:43Z

# 0x140295EA0 notes (2r-8hy5)

f(x0, y0, x1, y1, nSteps, Array_1400959F0* pOut): reserve 2n+1, append (0,0), d = (x1-x0, y1-y0); if |d|^2 < 4 scale
by 4; v = |d|^2 < 16 ? 2*(dy, -dx) : (dy, -dx); halve v (signed /2) while |v|^2 > 3; then for k = 1..n append k*v and
-k*v. Append is the 0x140285A40 pattern for 8-byte points (aliasing index taken before the reserve).
candidate.cpp has the same code shape (same loops and spills) but 623 vs 607 bytes: the register assignment differs
(original: n in r14, y0 in r15d, y1/dy/step-y share esi, step-x in ebp; ours puts dy in r14d and n in r15), so the
extra bytes are REX prefixes. Tried reusing the parameters as dx/dy/step-y and an explicit accumulator loop.
