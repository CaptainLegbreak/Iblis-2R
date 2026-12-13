
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:12:52

# 0x140726400 (lane 3, 2r-djd1)

Protobuf SerializeWithCachedSizesToArray for a message with field 1 (int64 at +0x18, writer 0x140711FE0) and field 2
(bool at +0x20, writer 0x14071CC80), then unknown fields through 0x140A6CCA0 (tail call with &metadata at +0x08).
candidate.cpp has the logic; it differs only in registers: the original keeps the message pointer in r11, a volatile
register, across both calls (LTCG custom calling convention for these writers), so it saves no rbx and has no push.
Not reproducible from one translation unit.
