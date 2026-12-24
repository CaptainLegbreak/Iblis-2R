
## 2r-cx7a (claude), 2026-12-22 13:25:20Z

Code equal at 354 bytes but for where the new string's reference lives: ours puts tNew in home slot 2 (frame 0x20, rbp saved in slot 3), the original keeps it in the frame at rsp+0x20 (frame 0x30) with rbx and rbp in slots 1 and 2 and slots 3-4 unused. Passing the text as a {pointer, length} struct is what stops rsi/rdi going to home slots (without it 362 bytes); SetLength's loop is for (i = 1; i < nOld - nNew; ++i) p[--n] = 0. Tried: tNew in a 16-byte holder (rsi/rdi go back to home slots), alignas(16), a second view for the output buffer, one-member count structs, by-value/by-reference inner function.
