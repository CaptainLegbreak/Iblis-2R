
## 2r-lanes0709-esk (esk), 2026-12-16 17:57:28

Input deadzone check: records stride0x1C8, owner+0x10, vectors+0x20/+0x28, threshold state+0xE48. Global volatile/atomic flag141E28F1A already proven in14015F0C0; selects immutable default vector14161FB68. Owner or either squared-vector-length >= threshold squared returns true. Baseline146 B; explicit final true/false and negated-mode accessors produce exact147 B shape,12 differing bytes only individual X/Y loads reversed. Scalar-local accumulation, dot helper, and reversing equal magnitude terms do not select original load order. No volatile float reads introduced. Twelve-byte honest source retained.
