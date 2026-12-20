
## 2r-uct3 (claude), 2026-12-20 01:08:13

# 0x140DD4B80 locked middleware refresh: unused callee-saved save

The prologue pushes r14 and the body never uses it, which is the known dead-end family (an unused callee-saved
save that plain source does not reproduce). Logic for whoever picks it up: if the handle at +0x1D0 is already set,
return 0. Otherwise take the critical section at (+0x28)->+0xC10 when there is one, read the minimum at
(+0x28)->+0x7D4, call 0x140D9E440 if +0x1D0 became set (return its non-zero result), else clear +0x1D8 and call
0x140D9E290(this, &this->+0x1D0, max((+0x28)->+0x7D0, minimum)); leave the section and return that result.
Both callees are middleware.
