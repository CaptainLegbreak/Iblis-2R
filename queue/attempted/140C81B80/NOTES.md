
## 2r-mkh0 (esk), 2026-12-17 03:51:32

160/163 initial: indexR14/valueRBP vs nativeindexRSI/valueR14, unused saveRSI vs native unusedsaveRBP. Positive cache branch and qualified state load recover native MOV32 beforeCMP and broadCFG162/163; input register roles stillswap1B prefix penalty. Actual RAII Guard162 and std::unique_lock<SRWMutexView>162 same; no dummy register uses/formals. Four grounded compiles. Source uses labelled qualified state read and ordinary mutex ownership as inferred views, no original guard class identity proved. Original guarded image, recovered pages excluded.
