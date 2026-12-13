
## 2r-5d28 (claude), 2026-12-13 01:40:13

Builds a 0x14-byte parameter block (pointer, two ints copied from pSource, kind 0x22) on the stack and forwards to 140FBF8D0 with shuffled arguments.
Only difference: frame is sub rsp,0x68 with the block at rsp+0x40; ours is 0x58 with the block at rsp+0x30. Same unexplained 0x10 gap as 140FC2AA0/140FC29E0/140F1D570.
Tried: separate fields, nested source struct copy, aggregate init, an inline by-value builder (adds code).
