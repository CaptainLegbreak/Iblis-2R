
## 2r-8hy5 (claude), 2026-12-14 15:41:10

# 140929540 range construct

Same shape as 140710B40 (element SSO init, then sub_1405A3500 per element). Ours keeps two pointer induction variables; the original keeps the dest pointer plus a fixed src - dest offset, 2 bytes shorter. No natural source shape (for, while, STL-style backout struct) gives the merged IV: loop IV / PGO layout.
