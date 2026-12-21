
## 2r-8hy5 (claude), 2026-12-14 15:40:12

# 140710B40 range construct (0xB98-byte elements)

Source matches the logic exactly (SSO init then sub_14070EED0 per element). Ours keeps two pointer
induction variables (src and dest, both stepped by 0xB98); the original keeps one (dest) plus the
fixed difference src - dest in rdi, so it is 2 bytes shorter. That induction-variable choice did not
come from any natural source shape tried (for loop, while loop): loop IV / PGO layout.

## 2r-twin4 (claude), 2026-12-21 19:36:37Z

# 140710B40

Range construct loop (0xB98-byte elements). Logic matches but our loop keeps two pointer induction variables (src and dest, each stepped by 0xB98); original keeps one (dest) plus a fixed src-dest difference in rdi and is 2 bytes shorter. Tried for-loop/while forms before; loop IV choice/PGO layout. Best source remains the matching-logic for-loop.
