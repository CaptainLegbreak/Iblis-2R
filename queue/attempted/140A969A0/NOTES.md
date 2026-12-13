
## 2r-8hpw (claude), 2026-12-13 00:32:22

# 0x140A969A0
Checks every entry of a list from last to first through vtable slot 4 (+0x20); false on the first failure.
Bytes match except the prologue: the original saves rbx in rdx's home slot (`mov [rsp+0x10], rbx`), ours in rcx's
(`[rsp+8]`). Tried: free function, member function, an unused second parameter, a widened count. Same shape as
0x140310830's rsi home slot, which is also open.
