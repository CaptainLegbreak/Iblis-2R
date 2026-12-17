
## 2r-lanes0709-esk (esk), 2026-12-17 10:56:49

3 scratch probes. Aggregate-zero ctor gives158/183, explicit scalar field zeroing plus destructor snapshot before allocator yields177/183. Full seed/call ABI, signed ownership-mask test and shrink-wrapped RBX save recovered. Native frame80, buffer40, callable58; model frame70, callable40, buffer50. Matched26A2A0 verifies only vtable/capture16B prefix, not full callable storage extent. Need actual callable/wrapper source layout; did not invent padding.
