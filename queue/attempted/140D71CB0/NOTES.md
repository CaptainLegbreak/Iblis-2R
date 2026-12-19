
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:45:51

# 0x140D71CB0 notes (lane 4)

Home-slot family. best.cpp is the same size and every instruction but the saves: the original has a 0x30 frame,
saves rsi/rbp at [rsp+0x20]/[rsp+0x28] inside the frame and rbx in r8's home ([rsp+0x50]); ours has a 0x20 frame
with rbx/rbp/rsi in the rcx/rdx/r8 homes. Body matched with: int cached size, the slow path written first
(`if (nBufferSize < nSize) { SerializeWithCachedSizes; return; }`), then the direct-buffer path with a null check.
Tried for the frame: helper arguments by const reference, 3 and 4 declared (unused) parameters. No change.
