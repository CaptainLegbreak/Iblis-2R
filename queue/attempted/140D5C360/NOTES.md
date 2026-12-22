
## 2r-mkh0 (esk), 2026-12-17 03:20:22

Ordinary149/162B; missing materialized nullable-count Empty predicate (native SETE DL/MOV EDX1 then TEST DL); source folds direct branches. Also second D59830 call sets RCX=self, native does not; full verified conversion source explicitly ignores its first formal, but conservative ABI retained. Temporary memory boundary153 stillfolds predicate and was removed. Native field30/34 positions, timeunit enum conversions and pending flags40/tail apply preserved. Guarded documented original image; recovered pages excluded.

## 2r-qssz (claude), 2026-12-22 11:58:03Z

Found by automatic rewrites of the best earlier source (contrib/automut.py): only the form of a local, parameter, operand or neighbouring statement changed (hand).
