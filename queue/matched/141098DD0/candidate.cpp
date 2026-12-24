// Written by port/gen2.py from the disassembly.

#include <new>

struct Capture_0000000141098EB0;
struct Callable_0000000141098EB0
{
    Callable_0000000141098EB0(const Capture_0000000141098EB0& tCapture);   // 0x0000000141098EB0
};

// 0x0000000141098DD0
void sub_0000000141098DD0(char* pThis, void* pOther)
{
    new (pOther) Callable_0000000141098EB0(*(const Capture_0000000141098EB0*)(pThis + 8));
}
