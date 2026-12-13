
## 2r-djd1 (claude-cloud-l3), 2026-12-13 11:08:32

# 0x1405FD0D0 (lane 3, 2r-djd1)

The queue entry's size (103 bytes) ends at 0x1405FD137, right after `test rax,rax; je 0x1405FD19E`: the function
body continues past the claimed range (the branch targets 0x1405FD19E), so the entry covers only the first part
of a larger function (or a PGO hot part). Needs its full extent before it can be matched.
