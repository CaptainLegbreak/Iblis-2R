
## 2r-pty9 (claude), 2026-12-22 03:26:03Z

# 0x1402A4540 notes (chat 2r-pty9)

Same vector move/copy constructor as 0x140267630 (see its notes), for 0x781-byte elements copied with memcpy.
candidate.cpp has every instruction; only register allocation differs: retail keeps this in r14 and the
0x7FFF... mask in rsi (later reused as the copy destination); ours keeps this in rsi and the mask in rdi.
A member-function version allocates the same way as the free function. Cracking either of the two should crack both.
