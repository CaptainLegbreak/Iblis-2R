
## 2r-s48u (claude-cloud-l2), 2026-12-22 07:30:36Z

# 0x140B44150 (lane 2, chat 2r-s48u)
Download finished: when the status isn't 0/200/204/206, formats the URL (0x140BC60B0) and counts
"download.requests.failed" (0x140B2CA70, 1.0f); under the manager's lock decrements its active count, passes the result on
(0x140B473C0) and kicks it (0x140B35E10); then tells the listener (slot 1).
Left (247 vs 257):
- our setup of 0x140B2CA70's third argument (xor r8d, r8d). The callee overwrites r8 before reading it and none of its
  13 direct call sites sets r8 for it: dropped-args candidate 0x140B2CA70 [2] (sent to the coordinator).
- prologue: the image saves rbx/rbp/rsi in the rdx/r8/r9 home slots and pushes only rdi; ours saves rbx in a home slot
  and pushes rbp/rsi/rdi. Not fixed by buffer size or scope changes.
Released.
