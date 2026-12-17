
## 2r-lanes0709-esk (esk), 2026-12-16 22:50:50

Split validated inclusive input rectangle against unit.bounds38 x/y/width/height; right and bottom overflow produce up to3 outputs. Flat source raw251/norm244 vs252 lacks retail RBX/RDI caches. Capturing initial top, output-copy bottom and left restores savedRBX/RDI/native stores, raw263/norm256: remaining top/bounds/limit register allocation RDX/RCX/R11 vs nativeR11/RDX/RCX causes4 extra encodedbytes. Ordinary reusable SplitBounds helper boundary labelled non-original produces same256. No fake alias or unused operand. Three bounded probes. Tool raw distance may retain first251 source even though latest256 closer in structure; latest source remains private work candidate.
