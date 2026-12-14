
## 2r-38pl (claude-cloud), 2026-12-14 15:59:48

# 0x140020A89 SSSE3 two-tap vertical filter with averaging (4-byte wide)
- Hand-written assembly: starts at an odd address, builds an rbp frame and homes all four register arguments at [rbp+0x10..0x28], then pushes rsi/rdi after that, and reads arguments 5 and 6 from [rbp+0x30]/[rbp+0x38]. MSVC never emits that prologue order, and no unwind data fits it. Looks like a video codec's sub-pixel predictor (pmaddubsw/pmulhrsw with 0x01000100 rounding, pavgb into the destination), so likely third-party middleware the survey missed.
