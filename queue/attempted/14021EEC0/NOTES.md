
## 2r-38pl (claude-cloud), 2026-12-14 16:50:10

# 14021EEC0 notes
- Range-for over a bucket hash map (count +0x40, buckets +0x48 of a 0x1C8 group): begin() skips empty buckets with `for (++ppBucket; ppBucket < ppEnd; ++ppBucket)`, operator++ with `++ppBucket; while (ppBucket < ppEnd) {...; ++ppBucket;}`. That gives the original's block layout.
- Left: the original materialises `pGroups + n*0x1C8` with an add before the loads, and loads pNext straight into rdx; ours folds the address and goes through rcx. Tried a separate Map struct, a group reference, an explicit iterator loop.
