# 0x14119A280 notes (2r-q7hd)

Protobuf ByteSize. The original keeps the running size in a caller-saved register (r8/r10, and the message in r11) across
the calls to 0x14110AD10 / VarintSize64 / Size(0x1409F32A0): LTCG knew those callees leave it alone. Parked per
MATCHING_LESSONS ("A value kept in r10/r11 across a call"). best.cpp has the logic where written.
