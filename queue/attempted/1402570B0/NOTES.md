
## 2r-lanes0709-esk (esk), 2026-12-17 01:48:16

Three compiles direct temporary buffer partition224vs241, mutating first iterator inert, RAII engine Temporary object also224. Native holds scanRBX,outputRDI,endRSI,tempR14 across loop; ours scanRCX,outputRBX,endRDI,tempRSI (one fewer nonvolatile). Same9B temporary alloc/zero, selected22 buffering,memcpy tail andzero tail semantics. No synthetic saves/padding introduced.
