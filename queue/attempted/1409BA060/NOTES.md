
## 2r-mkh0 (esk), 2026-12-16 22:18:06

156/158B UTF16 chain predecessor search. Full lexical comparison is reverse wmemcmp then int32 length difference; original retains XOR/test of equal-prefix result. Straight equality optimized comparison to121B; labelled separate sign predicates preserve full comparison and give156B. Captured lengths160B allocate minus-one toR14 instead ofEBP; ternary compare/min staging166B. Genuine UCRT inline wmemcmp versus equivalent loop same.8 probes; final156B labelled source retained, no identical/dead arms. Guarded documented original image; recovered pages excluded.
