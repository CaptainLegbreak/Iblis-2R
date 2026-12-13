
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:08:12

# 0x14006EEE0 (lane 2r-s48u)

candidate.cpp has the bucket unlink and tail call. Retail keeps nUnitId in r9d and nUnitType in edx across the call to 6CEB0 (volatile registers), which only works because LTCG knows 6CEB0 leaves them alone; our build must save them. Not matchable without LTCG.
