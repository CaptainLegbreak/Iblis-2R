
## 2r-mid1 (claude), 2026-12-21 12:32:22Z

# 1412CC3E0

Best source is in candidate.cpp. It compiles to 167 bytes; the original is 168 bytes.

The logic matches. Two code-generation gaps remain:
- Register allocation: original keeps the buffer in RSI and the new block in RBP. Ours keeps the buffer in RBX and the new block in RSI.
- The original subtracts the old data pointer directly from memory (`sub rax,[rsi+0x20]`) and later reloads it for free. Our copy loads it into RCX first and reuses RCX at the free call.

Tried: char*/void* data types, raw pointer delta expression, local delta, local old pointer, and function-pointer casts. The gaps do not change.
