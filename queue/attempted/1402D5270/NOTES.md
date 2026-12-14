
## 2r-38pl (claude-cloud), 2026-12-14 18:37:02

- Semantics: dx = x2-x1, dy = y2-y1; if |dx| >= 2|dy| then dy = dy<0 ? -1 : dy&1, else if |dy| >= 2|dx| the same
  for dx; clamp both to [-2,2] (compares against -1 and 1); return 4*(sx+3) + sy + sx (= 5*(sx+2) + sy+2).
  The original holds -2 in edx and 2 in r8d (cmov sources, `lea r10d,[rdx+1]` for -1) and uses rbx; ours uses
  immediates and no rbx. Best so far DIFF 57 with an inline Clamp(v, -2, 2). The `dy&1` arm is odd: perhaps a
  `% 2` the compiler simplified on the non-negative side, or a sign helper; untested.
