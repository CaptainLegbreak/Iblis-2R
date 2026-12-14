
## 2r-8hy5 (claude), 2026-12-14 15:43:50

# 140A20FD0 job queue finish (lock-free pushes)

Logic matches (current job moved to pending, then each pending job gets result/context and is pushed
onto the done list or its owner's free list at +0xE0). Differences: the original branches on the
cmpxchg flags directly (no cmp of the returned value against the comparand), keeps zero in r11 and the
result in rdx so it saves no rbx, and jumps from the "current job" block straight into the loop body.
for-loop and do-while CAS shapes both emit the extra cmp and an rbx save: register allocation /
jump threading.
