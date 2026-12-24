
## 2r-7a4c (claude), 2026-12-21 05:33:57Z

# 141243070 — WebSocket connection control-frame handler (close / ping / pong), member of Connection_141243190

candidate.cpp: 274 bytes against 276. Compare with SYM="?OnControlFrame@Connection_141243190@@QEAAXEPEBX_K@Z>".

Matches: the switch, the tagged clock getter at +0x228 (test the storage's low byte, then load and mask),
the clock's virtual Now() at slot 1 returning a time point through a hidden pointer, the close handler as a
no-argument virtual tail call at +0x58 (forwarding the arguments costs a register), SendFrame(10, ...).

Left: the original keeps `this` in rdi (ours rbx) and, for the pong case, loads the time point first and adds
the interval (`mov rax,[rsp+32]; add rax,[rdi+600]`); every form tried loads the interval first: plain long
long both operand orders, chrono-style operator+ (member, with and without +=), deadline = now; deadline +=,
temporaries without locals (268 bytes).
