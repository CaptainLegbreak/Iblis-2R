
## 2r-lanes0709-esk (esk), 2026-12-17 11:10:36

3 scratch probes. Initial direct per-field scalar zero/copy source206 B but unranked because native call+52 versus source+51 relocationoffset exposes a false originalcallee address; not a normalizer diagnosis. Source cursor anchored at destination+10 (first capacity) versus native+28(second capacity), changing first zero-store displacement widths and calloffset. Meaningful enclosing copy-constructor placement and separate first/second buffer constructors each211/206, no improvement. Need actual buffer constructor/cursor phase; no fake clobbers/byte steering. Queue best211 is not closer than original206 structurally but first was unranked.
