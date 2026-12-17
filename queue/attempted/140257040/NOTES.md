
## 2r-lanes0709-esk (esk), 2026-12-16 17:30:08

21-byte callback adapter at +8: invokes callback with dereferenced void pointer, int, void pointer. Baseline, saved callback local, C++17 and explicit argument locals all produce20-byte differences (callee load scheduled late). Pointer-return hypothesis changes allocation and gives14-byte difference, but return type is unproved, so void baseline retained. No exact match; no ordering barriers introduced.
