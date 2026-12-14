
## 2r-8hy5 (claude), 2026-12-14 19:21:27

# 14124D5C0
Protobuf-style ByteSize of a one-of (case at 0x20: 1 = uint32 varint at 0x18, 2 = sub-message at 0x18 via
sub_14118E1C0) plus unknown fields (sub_140A6CFB0), cached at 0x14. Shape and branches match.
Same family as 1411D5C10: the original holds the running size in r8d across the call to sub_140A6CFB0 (volatile
register live across a call, known to LTCG), so ours saves it in rbx and every register and the prologue differ.
