
## 2r-lanes0406-esk (esk), 2026-12-17 04:42:37

Four scratch compiles, all 270 B versus 271 B native. Original-image SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; runner coverage enforced throughout, no recovered-page reads.

Empty-destination move/reuse array; source owned steals allocation, source nonowned moves each 16-byte shared pointer and clears source fields. Valid signed integer address delta models native count without unrelated-object pointer subtraction. Actual allocator getter canonical declaration, explicit slot-one allocation ABI.

Native zero RSI exists before source ownership comparison and is shared across both arms. Ours compares signed flags to immediate zero, then creates zero in each arm; destination RSI (native R14), zero RDI (native RSI), count R14 (native RBP), end RBP (native RDI). This is a broad register/cursor allocation issue, not a one-byte sole residual. C++17 plus source-size-before-data snapshot was inert; raw capacity flag accessors inert; early destination-size initialization inert. Restored original baseline; no invented unused ABI slot, storage or clobbers. Complete source retained. Four compiles, source mechanism flat; rotate for fresh eyes.
