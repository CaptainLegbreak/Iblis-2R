
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 10:44:05

# 0x141320D30 fold one int sample into running stats {average, min (0 = unset), max, total}

best.cpp is the same size; only the average store is scheduled differently (10 bytes): the original stores the new
average at [rdx] before loading the min at [rdx+8]; ours loads min first. The total part matches with
`double dTotal = pStats->dTotal; if (nMode != 1) dValue = 1.0; pStats->dTotal = dTotal + dValue;`.
Tried: average in a local, ternary average, flipped min/max comparisons.
