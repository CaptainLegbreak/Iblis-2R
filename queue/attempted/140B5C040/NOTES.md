
## 2r-8hy5 (claude), 2026-12-14 11:14:12

# 0x140B5C040
Logic and loop match. Differences: the original holds the table in rdi (pushed) and shrink-wrap saves rbx,
ours swaps them; it also tests the closed flag with movzx/test where ours uses cmp byte.
Family: saved-register permutation.
