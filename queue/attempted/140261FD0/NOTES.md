
## 2r-lanes0709-esk (esk), 2026-12-16 23:24:32

186B pathtrim candidate same length/35 operandbytes differs: nativezeroXMM2, velocitiesXMM3/4 and currentX/Y R8/R10 cached before conversion/counttest; oursvelocitiesXMM2/3,zeroXMM4,currentY/X R8/R10 loaded after counttest. All loop/negative-dot/indexbound semantics, pointpackedDWORD, memcpy compaction andbytecount writes match. Explicit current-coordinate locals inert; normal x-first dot spelling also inert (same body). Three source probes with flat bodydiversity; stop grammar repeats. Need actual vector/getter source boundary, not fake floating constant aliases or register uses.
