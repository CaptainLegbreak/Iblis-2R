
## 2r-w2zu (claude), 2026-12-12 22:24:01

Not a target: UCRT _strrev (reverse a string in place); between identified runtime functions.

## 2r-t07m (claude), 2026-12-16 14:03:59

UCRT _strrev (in-place string reversal), compiled with /O1 (optimize for size: 8-bit loads without zero-extension and no loop alignment padding). Under the fixed /O2 flags, MSVC emits zero-extending loads and 16-byte inner-loop alignment padding (60 bytes vs 55 bytes).
