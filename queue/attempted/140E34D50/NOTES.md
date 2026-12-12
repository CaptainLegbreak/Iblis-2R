
## 2r-pty9 (claude), 2026-12-12 23:50:03

Original keeps pContext in r11 across the call to sub_140E29EA0 (a volatile register, so the compiler knew that callee leaves r11 alone, probably from whole-program optimisation); ours must save it in rdi and push it. The rest (GS cookie, 0x40-byte buffer, call through g_141999868) is the same.
