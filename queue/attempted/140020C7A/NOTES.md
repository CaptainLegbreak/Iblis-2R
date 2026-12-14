
## 2r-8hy5 (claude), 2026-12-14 11:47:31

# 0x140020C7A
Not compiler output: a hand-written assembly routine (starts at an odd address inside an assembly block, rbp frame,
homes all four argument registers, pushes rsi/rdi after the homing, no unwind entry, SSSE3 pmaddubsw/pmulhrsw
loop over rows). MSVC /O2 never emits this frame shape, and inline asm is forbidden, so it cannot be matched.
