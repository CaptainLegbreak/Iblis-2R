
## 2r-7a4c (claude), 2026-12-22 03:29:48Z

# 140D811D0: handle lookup (the FindEntry of 0x140D7FA20, inlined), then reads the slot's int at
# +0x288 into *pValue, provided the slot's object at +0x90 has flag 0x10. A failed lookup also
# clears *pValue. Errors: 0x24 no object, 0x2F not ready, 0x25 null out

candidate.cpp: 1 byte off. The single `int nResult` with if/else-if, returned once, gives the
original's tail-duplicated `mov eax,ecx` returns.

What's left: with the handle typed `unsigned int`, ours copies it as `mov r11d,ecx` where the
original has `mov r11,rcx`. That suggests a 64-bit parameter. But every 64-bit form (the
unsigned long long the siblings use, long long, void*, FindEntry taking u64, and all orders of the
serial/index/type lines) swaps r9/r10 (index against the list head) and gives 9 bytes off. A
by-value 8-byte struct gives 319 bytes.
