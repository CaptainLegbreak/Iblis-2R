Byte vs range iterator twin: 14013E560 uses byte NUL loop (cmp byte [rax],0; inc qword [rsi]); 14013E350 uses [rsi]/[rsi+8] range; same callees 1400DCD90/140BC9980/140BC9CC0/cookie.
