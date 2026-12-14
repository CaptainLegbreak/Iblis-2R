
## 2r-8hy5 (claude), 2026-12-14 07:30:03

# 0x1401A0690

If the UI global is set, the rect comes back by value from sub_140655F20(sub_140655E30()), else it is zeroed; then sub_1401A0330(width/2, height/2, arg1, arg2, 1) using the upper half of the 16-byte rect. Ours is 125 vs 129: the original copies the whole rect through a pointer (lea rax; movups; psrldq 8) and zeroes with an unaligned store; ours reads the upper qword straight from the stack. Taking the address or using a ternary adds a stack cookie. Likely an inline helper whose exact shape is unknown.
