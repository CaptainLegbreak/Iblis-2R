
## 2r-q7hd (claude-cloud), 2026-12-21 22:35:26Z

# 0x14121EAF0 notes (2r-q7hd)

Protobuf ByteSize. The original keeps the running size in a caller-saved register (r8/r10, and the message in r11) across
the calls to 0x14118F2C0 / VarintSize64 / Size(0x140A6CFB0): LTCG knew those callees leave it alone. Parked per
MATCHING_LESSONS ("A value kept in r10/r11 across a call"). best.cpp has the logic where written.
