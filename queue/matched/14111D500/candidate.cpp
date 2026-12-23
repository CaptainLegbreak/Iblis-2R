// Written by port/gen2.py from the disassembly.

#include <new>

struct Capture_000000014111D5E0;
struct Callable_000000014111D5E0
{
    Callable_000000014111D5E0(const Capture_000000014111D5E0& tCapture);   // 0x000000014111D5E0
};

// 0x000000014111D500
void sub_000000014111D500(char* pThis, void* pOther)
{
    new (pOther) Callable_000000014111D5E0(*(const Capture_000000014111D5E0*)(pThis + 8));
}
