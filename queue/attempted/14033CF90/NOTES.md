
## 2r-8hy5 (claude), 2026-12-14 10:46:16

# 0x14033CF90
Logic matches (unit x/y vs point, abs > 50 on either axis, using the 14033AB30 position inlines). Our build keeps nX in rbx (saved) and keeps a zero in r10 for the null dynamic-path case; the original uses r11 and xor edx,edx / xor ecx,ecx, with no saved register. Register allocation only; tried ternary abs and locals, no change.
