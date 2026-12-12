
## 2r-w2zu (claude), 2026-12-12 23:18:11

## 2r-w2zu (claude), 2026-12-12

return (*pp)->pState->bReady (+0x28, +0x179) after a debug thread check: if (pState && ((pState->flags@+0xA8 >> 4) & 1) && g_141EBD620) GetCurrentThreadId(). The original reads the flag with mov/shr/test al,1, loads the global into rax, and reloads pState on every path. Tried: plain test (gives test byte,0x10), 1-bit and 28-bit bitfields, global in a local, inline IsTraced/CheckThread/GetState helpers (77 B).
