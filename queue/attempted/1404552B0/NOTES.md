
## 2r-l22d (claude), 2026-12-23 18:52:55Z

The attached source gives every instruction of the image once arguments 9 and 10 of 0x1403ACFE0 (reviewed as unused) aren't passed;
the only difference left is the frame size: 0x210 in the image, 0x200 in the copy without the two arguments. tools/stackargs.py can add
that room, but not where rbp is set by `lea rbp, [r11 - x]`, and not where the full unit saves one more register (r12 here, for the zeros).
A draft for both is in d2r/lane22/for-lane24/stackargs-frame-and-tail (not in the repo, needs lane 24 and a review); with it the source is EQUAL.
