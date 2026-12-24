
## 2r-lanes0406-esk (esk), 2026-12-17 06:23:51

Original-image provenance: mandatory guarded runner and original88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c image, recovered pages excluded.

Observed40-byte String array storage transfer. Source owner-bit clear path steals data/count/capacity and resets source capacity/count/data. Tagged nonowner source requires element moves into destination storage, allocating when count exceeds capacity or destination is owner. Actual signed element pointer difference is retained, allocator slot actual allocate(bytes,16), String move steals owner storage or calls canonical05CDA0 for local-source text. String reset is actual localbuffer/count0/tag800F/terminator0. Node/source extent40B established by actual loopstride, not fabricated padding.

Faithful baseline388/native383. Source selfRSI/sourcecursorRBX/destinationRDI versus native selfR14/sourceRDI/destinationRSI; zeroR15 is materialized only inside each branch rather than once at entry. Scalar String source-data snapshot regresses407 and changes lifetime/cursor decisions. C++17 inert388. True Array move-constructor initializer390 is a hypothesis not established by retail (destination capacity is reused); not retained. Actual std::uninitialized_copy over move_iterators is inert388. No flags, fake fields, padding or unused arguments introduced. Initial clean scalar source restored from private088280-first388.cpp; qualified storage not used.

Full BRIEF read. Previous-build exact pair93847 00A3930 is listed, but no verified source file for this VA/pair exists in local refs, so no port tool bypass attempted. Canonical05CDA0 andBB4BD0 declarations used. Need genuine storage/value helper boundary rather than repeat RA spellings. No EQUAL or helper-parity claim.
