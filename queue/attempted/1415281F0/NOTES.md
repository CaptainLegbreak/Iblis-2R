
## 2r-8hy5 (claude), 2026-12-14 07:21:12

Bit-test form: the original tests has-bits 1..3 with shr+test and builds the first term with neg/sbb; ours folds them into test-immediates (masks, shifts and bitfields tried).
