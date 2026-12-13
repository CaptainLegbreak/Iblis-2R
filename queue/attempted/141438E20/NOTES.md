
## 2r-lym7 (claude), 2026-12-13 00:55:30

# 141438E20

Logic and layout match; MSVC keeps the popped text in rax and the strlen counter in rcx, while the original keeps the text in rcx with a separate null path. Tried inline helpers, a result variable and reordered checks.
