
## 2r-djd1 (claude-cloud-l3), 2026-12-13 16:48:05

# 0x1401AF600 (lane 2r-djd1)
Handle lookup: owner = 0x1401B19B0(ctx); block = (handle >> 8) & 0xFFF must be < (end - begin) of the block table at
+8/+0x10; slot = low byte; a slot whose low 20 bits are all set is empty; else returns owner->+0x38 + slot * 0x250.
The original reads the slot twice (once for the 20-bit check, once in full for the multiply) through a precomputed
byte offset (lea rdx,[rax*4]); ours CSEs the two reads (104 vs 111) with a bitfield, a cast, and a union of the two.
