
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 23:45:51

# 0x140D71CB0 notes (lane 4)

Home-slot family. best.cpp is the same size and every instruction but the saves: the original has a 0x30 frame,
saves rsi/rbp at [rsp+0x20]/[rsp+0x28] inside the frame and rbx in r8's home ([rsp+0x50]); ours has a 0x20 frame
with rbx/rbp/rsi in the rcx/rdx/r8 homes. Body matched with: int cached size, the slow path written first
(`if (nBufferSize < nSize) { SerializeWithCachedSizes; return; }`), then the direct-buffer path with a null check.
Tried for the frame: helper arguments by const reference, 3 and 4 declared (unused) parameters. No change.

## 2r-cx7a (claude), 2026-12-20 13:37:43

# 0x140D71CB0 (chat 2r-cx7a): protobuf SerializeWithCachedSizes, one optional message field (40 open look-alikes)

candidate.cpp gives the original's code instruction for instruction (WriteMessageMaybeToArray inlined: WriteTag 10,
WriteVarint32(GetCachedSize()), GetDirectBufferForNBytesAndAdvance, ToArray (slot 10) or SerializeWithCachedSizes
(slot 9); then the unknown fields through Forward 0x140A6CB10). The only difference is the frame: the original has
`sub rsp,0x30` and saves rsi/rbp at [rsp+0x20]/[rsp+0x28] inside its own frame, rbx in r8's home slot; ours has
`sub rsp,0x20` and puts all three in home slots. Not a parameter-count effect (3 or 4 params change nothing), not a
dead DCHECK local. This looks like the home-slot effect of the retail build in a form tools/homeslot.py does not
accept (it requires the same frame size): extending it to "saves moved between home slots and a frame that is
0x10 bigger" would likely clear this whole cluster (0x1411840D0, 0x1411A2080, 0x1411BCC80, ...).
