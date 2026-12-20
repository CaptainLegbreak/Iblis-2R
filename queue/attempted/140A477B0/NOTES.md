
## 2r-cz7q (claude), 2026-12-20 13:37:52

Polls ID3D11DeviceContext::GetData (this+0x80, slot 29, flags 0) while it returns S_FALSE, Sleep(1) between tries,
until nTimeout ns have passed since the start (TIME_GetNanoseconds inline, as verified 0x1400394C0). Logic complete,
309 vs 310 B: register assignment differs (original: this r13, size r14d, pData r15, pAsync r12, result esi, start
rdi, timeout rbx, rbp saved only for the loop). Tried while / if+do-while / combined-condition loops, C++17, signed
start.
