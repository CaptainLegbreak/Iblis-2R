
## 2r-lanes0709-esk (esk), 2026-12-16 22:44:40

96B memcpy followed normalization42 quest-state groups16bits: clearbits13/14, setbit15 whenbit1. Plain quest-index loop0..41 with affine indices884B due constant loop unrolling/strength reduction. Signed64 bit iterator14..<686 step16 gives221B vs218 and keeps dynamic global inverse/bit-mask tables, but chooses bit1 induction and lacks native separate42-iteration counter. Native uses bit14 RAX with subtracting counterR10 and fixedOR80 for bit15, onlyClear/Test useglobalmask tables. Replacing Set with actual bitshift and countdown42 makes compilerunroll892B, rejected. Three grounded distinct source shapes; need lateinline/loop-phase mechanism, no runtime fake count or steering.
