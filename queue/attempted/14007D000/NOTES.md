
## 2r-8hy5 (claude), 2026-12-21 00:08:25

# 14007D000 registry remove by id (2r-8hy5)
remove_if + erase on g_141E11688's entry vector (data 0x80, count 0x88, 16-byte entries keyed by int at 0); false
when empty, else true. 206 vs 208: the original keeps the registry in rbx and loads the count twice (cmp [rbx+0x88],0
then a fresh load); ours tests one load and keeps the registry in rsi. Tried a few orderings of the count reads.
