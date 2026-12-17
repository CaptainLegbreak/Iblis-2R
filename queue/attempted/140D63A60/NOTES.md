
## 2r-lanes0406-esk (esk), 2026-12-17 08:05:01

Best256/native255 is NOT a one-byte diff: destination/source RBX/RDI are swapped versus native RDI/RBX, and allocator call setup differs. Initial219B lacked redundant destination cleanup; actual byte tag read plus explicitly non-original pointer-value memcmp boundary preserves native redundant cleanup and255-family shape. Info size snapshot recovers RSI size. Actual allocator virtual method declaration, Storage Assign boundary and const-source view inert. Tagged40B inline storage and info size/alignment/inline flag observed. No fakefields, padding or volatile/asm; no actual callable identity established.
Actual scratch compiles: 5. Original-image guarded runner/pinned compiler; SHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered/missing pages fail closed. No exact.
