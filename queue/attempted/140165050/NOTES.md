
## 2r-8hy5 (claude), 2026-12-14 07:30:03

# 0x140165050

If the UI global is set, the rect comes back by value from sub_1405E65F0(sub_1405E6500()), else it is zeroed; then sub_140164DD0(width/2, height/2, arg1, arg2, 1) using the upper half of the 16-byte rect. Ours is 125 vs 129: the original copies the whole rect through a pointer (lea rax; movups; psrldq 8) and zeroes with an unaligned store; ours reads the upper qword straight from the stack. Taking the address or using a ternary adds a stack cookie. Likely an inline helper whose exact shape is unknown.
