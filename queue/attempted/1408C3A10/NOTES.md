
## 2r-l27b (claude), 2026-12-23 09:56:52Z

Same as solved 0x1408A2A70 (EnTT view each). Only the home store of the unread visitor argument is missing: `mov [rsp+10h],rdx` at the start, which also moves the rsi slot. Tried eight shapes of the visitor's captured value, copies, and passing its address as an unread argument to 0x1408DF6F0 (that copies it to the stack twice).
