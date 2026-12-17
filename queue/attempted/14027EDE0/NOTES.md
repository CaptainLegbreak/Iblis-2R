
## 2r-lanes0709-esk (esk), 2026-12-17 02:17:10

Four source probes: initial269 B, cached scan variable plus key comparison order266B12diff, GetMaps nullable helper inert12diff, null-pointer carrier264B discarded. Restored266B12diff source; all remaining bytes lie in nullable player-data/map-base setup at+0D..26 (source loads dataRAX and zeroECX/CMOVE, native loads dataRCX and zeroEDI/CMOVNE). Hash, lookup, delete and all lazy saves/calls exact downstream. No synthetic padding/saves.
