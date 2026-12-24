
## 2r-fr7q (claude), 2026-12-21 06:16:33Z

## 2r-fr7q, 2026-12-21
Logic and layout match (owner +0x1B0 critical section, +0x288 dirty flag set with InterlockedExchange, +0x290 buffer
set with an SRW lock taken shared only when it holds more than one buffer; flag byte |= 2 per listed index, skipping
the previous index and g_0000000141C48F60). best.cpp is 2 bytes longer: register allocation (original: this in rsi,
list in rdi, previous index in ecx, loop index in r8d; ours rdi/rbx/r9d/edx, and our -1 load takes a REX byte), and the
final LeaveCriticalSection tail jump is `ff 25` in the original but `48 ff 25` from our compiler.
Tried: reordering the local declarations.
