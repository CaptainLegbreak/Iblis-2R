
## 2r-q7hd (claude-cloud), 2026-12-20 00:15:53

# 0x14118F460 notes (lane 2r-q7hd)

Protobuf ByteSize (five optional bools, 2 bytes each, plus the unknown-field size from 0x140A6CFB0, cached at
+0x14, returned with its varint length added). Same LTCG blocker as the ByteSize family noted at 0x140726470:
the original keeps the running size in r8d and `this` in r9 across the call to 0x140A6CFB0, which a normal
compile cannot do (ours saves rbx/rdi). candidate.cpp is the logic for when the matcher can model it.
