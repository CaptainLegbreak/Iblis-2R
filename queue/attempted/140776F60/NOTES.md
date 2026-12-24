
## 2r-lanes0406-esk (esk), 2026-12-17 03:02:18

# 140776F60
Three compiles, all200/221 B. Inferred UTF8-to-wide constructor, 512-wide inline storage, allocation hook and canonical three-argument fallback. Every operational instruction fits; native has independent null-allocation early-return epilogue (21 extra bytes), whereas compiler tail-merges it with normal exit and emits JE exit/JMP conversion. Nested count>=0, positive data condition with duplicated source conversion calls, and actual C++ constructor boundary all lower to same200 B. Native zero-size guard and negative count preserved. Best initial200 B retained. Need actual source/PGO early-return layout mechanism, not random padding.
Original-image compatibility: guarded runner, original dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered pages excluded. Compiled only.
