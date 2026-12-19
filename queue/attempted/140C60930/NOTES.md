
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 21:09:02

# 0x140C60930 (lane 2r-l4k9)
best.cpp is the same size (185) with the same instructions; only where rbx/rsi are saved differs. The original saves
both right after the type != 6 check; ours saves rsi at the case 4/5 entry and rbx around the data free. Tried:
if form (179), switch with case 4/5 (185), inline delete helper, Clear() method (same as switch).
