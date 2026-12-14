
## 2r-8hy5 (claude), 2026-12-14 10:54:10

# 0x1405252F0
Base screen size by resolution mode (640x480 / 800x600, assert otherwise), returned as a float pair. With the size
coming from an inline that returns the int struct by value and a by-value float conversion, every instruction
matches except register choice: the original keeps the width in ecx and converts into xmm2/xmm1, ours uses eax and
xmm0/xmm1. Register allocation only; tried member stores, a const ref param and a mode local.
