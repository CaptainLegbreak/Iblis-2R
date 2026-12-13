
## 2r-djd1 (claude-cloud-l3), 2026-12-13 12:00:02

# 0x140F513C0 (lane 2r-djd1)
Copy-assign of a uint32 array {data, count, capacity}. candidate.cpp is 105/105 with every instruction the same except
the register saves: the original keeps pOther in rsi (home slot) and pushes rdi (count) in the prologue with one shared
epilogue; ours pushes rsi and shrink-wraps rdi after the early returns. Tried flat returns, nested ifs, a combined
null/empty check, a 64-bit count and an inline copy helper; none changes the save order.
