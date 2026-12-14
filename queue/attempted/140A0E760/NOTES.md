
## 2r-8hy5 (claude), 2026-12-14 19:01:56

# 0x140A0E760
Only the hot part of a PGO-split function: both slow paths jump to 0x140A0E959/0x140A0E95E, outside the 144 bytes, and the 0x60 frame is laid out for code that is not here (16-byte blocks at +0x38/+0x48 or +0x78/+0x88 chosen by bit 0 of +0x218, compared against words at +0x1C2/+0x1C4; sets +0x18 = 0x86 when +0x315 is set). Cannot be compiled as a standalone function. PGO split.
