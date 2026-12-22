
## 2r-8hy5 (claude), 2026-12-22 12:46:58Z

## 2r-8hy5, 2026-12-22
Logger write: formats szFormat/va_list (args 6/7) into a 1 KB buffer through 0x140BC1A40 with the
0x141789030 writer (as 0x140064500 does), then calls the sink at this+0x18 (vtable slot 1) with level, args 3/4,
flags (| 2 when the mode from this->vfunc(slot 16)->byte 0xC lets the level through: mode 1 level >= 2, mode 2
level >= 1, mode 3 always) and the buffer. best.cpp has the same instructions; only register choice differs
(this in rdi not rsi, level in ebx not edi, arg 4 in r14 not rbx, sink in rsi not r14, flags in r10d not r9d).
The call written as pThis->pSink->Write(...) with an inline switch helper, a flags statement, and a separate
config local all came out the same or worse; automut gained 2 points only.
