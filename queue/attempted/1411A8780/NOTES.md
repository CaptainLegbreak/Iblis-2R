
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:22:27

# 0x1411A8780 (lane 3, 2r-djd1)

Protobuf SerializeWithCachedSizesToArray for a message with field 1 (bool at +0x18, writer 0x14071CC80) and field 2
(bool at +0x19, writer 0x14071CC80), then unknown fields through 0x140A6CCA0 (tail call with &metadata at +0x08).
candidate.cpp has the logic; it differs only in registers: the original keeps the message pointer in r10, a volatile
register, across both calls (LTCG custom calling convention for these writers), so it saves no rbx and has no push.
Not reproducible from one translation unit.
