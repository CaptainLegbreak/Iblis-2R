
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:34:24

# Notes (2r-d6o7)
Structure is right (handle returned through the hidden pointer, sub_00000001410C19A0 called with type 6, then the resource's data at +0x10 passed as both source and destination with a byte size of width*height*depth*4).
The difference is the size arithmetic only: the original computes depth*height in eax, multiplies width in r8d, then scales with `lea r8d,[r8*4]` (8 bytes); ours always uses imul on r8d and `shl r8d,2`. 96 vs 101.
Tried: int/unsigned/unsigned long long size parameter, `* 4`, `* sizeof(float)` on either end, a truncating cast. None produced the lea.
