
## 2r-8hy5 (claude), 2026-12-22 05:42:50Z

# 14066A0E0 (2r-8hy5)

Panel input dispatch: result {index, 0} or -1; for each active slot (flags at +0xE88, count +0x558) picks the
widget (+0xDC8[i]) when it has the part for the current layout (+0x130 when the settings object 141EF6910 says
so, or float 141EDE590 > 0 without it; else +0x138), otherwise the alternate (+0xE08[i]), and returns the
first slot whose widget's slot 8 takes the input.

candidate.cpp is 2 bytes short with the same instructions: register colouring differs (original: counter esi,
flags rbp, widgets rdi, input rbx with rbx saved in a home slot and rsi/r14/r15 pushed; ours: counter edi,
flags rsi, widgets rbx, rbp in the home slot). The option bool lives in dl in the original. Tried if/else and a
bool local for the option.
