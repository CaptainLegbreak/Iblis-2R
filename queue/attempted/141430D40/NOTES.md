
## 2r-8hy5 (claude), 2026-12-21 04:24:49Z

# 141430D40 — lite SerializeWithCachedSizes: strings 1 and 2, repeated message 3 (tag 0x1A), unknown bytes

Body matches as in 1413E9B70; only the prologue differs (original pushes rbx/rbp/rsi and leaves param home slots
1-2 alone; ours saves into home slots). Same push-style prologue family as 1413E8800, 1413E9B70, 14140D270.
