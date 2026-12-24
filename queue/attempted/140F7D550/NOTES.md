
## 2r-l40k (claude), 2026-12-23 21:30:05Z

## 2r-l40k (claude), 2026-12-23

Recompiled the best source: 1213/1216 against 1215 depending on the PGO layout. Tried indexing the weight loop by nBase + i
with nBase += nBatch after it (the frequency loop's form): worse (1221). equiv.py refuses it: the static's guard could be at
30 places of the original.
