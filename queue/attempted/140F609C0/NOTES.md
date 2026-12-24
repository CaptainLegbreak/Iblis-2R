
## 2r-lanes0406-esk (esk), 2026-12-17 09:22:56

5 scratch compiles. Best245/native243 is not2 actual byte differences. Tuple getter with32B entries, index min(count-1,index), three independently enabled pointers and Vec2 output. Native loads count before null-data test and allocates flags/index toR11/EBX/R8 differently; simple source sinks count and retains original index. Min spelling improves246→245; real At(unsigned) accessor inert245. Eager qualified count and bitwise boolean guard worse249/255; not retained. Native false branch twofloat zero value exactly modeled; no independent vendor identity established.

Original-image compatibility: mandatory guarded runner checksum88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered/missing pages excluded; pinned compiler and SDK.
