
## 2r-djd1 (claude-cloud-l3), 2026-12-13 12:17:00

# 0x140539AE0 (lane 2r-djd1)

Copy-assignment of a record: int at 0, 8-byte float pair at 4, int at 0xC, then an optional 16-byte value at 0x10 with its engaged flag at 0x20.

Best: 62 vs 106 bytes. The original keeps a 16-byte stack temporary (sub rsp,0x28; `movaps xmm0,[rsp]` reads it uninitialised on the not-engaged path) and does not jump-thread the second engaged test. Tried: plain std::optional-style assign, copy-construct a local optional then assign, copy-and-swap by-value operator=, align(16) value, __m128 value. All fold the temporary away (59-62 bytes).
Next idea: the temporary probably comes from an inlined helper that takes the value by value or returns an optional; find a sibling that calls the same record type.
