Byte vs range iterator twin: 140119120 uses byte NUL loop (cmp byte [rax],0; inc qword [rsi]); 140118F10 uses [rsi]/[rsi+8] range; same callees 1400C5580/140B4F5E0/140B4F920/cookie.
