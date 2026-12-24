
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:37:03

# 0x140F3E5E0 notes (lane 4)

Logic in best.cpp is right (view {data, count, stride or 4} tagged 0x19, GetReader slot 1, Read slot 2, memset
max(count*stride, 4) on failure) but ours is 139 bytes vs 193: our compiler folds the tag check away. The original
keeps the tagged value in memory across the GetReader call, copies it (movups 16 + movsd 8) to a second slot,
re-stores the count from a register into the copy, compares the copied tag with 0x19 and copies the view back over
the first slot (else zeroes 16 bytes). Tried: plain copy, by-value inline getter, union storage, memcpy copy;
all folded. Something makes the value's address escape before the virtual call (maybe a variant type with a
non-trivial copy, or the value passed to something), not found yet.
