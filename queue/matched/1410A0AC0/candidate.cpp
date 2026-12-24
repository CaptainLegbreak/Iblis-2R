// Written by port/gen2.py from the disassembly.

#include <new>

struct Bound_1410A0CD0;
struct Callable_1410A0CD0
{
    Callable_1410A0CD0(const Bound_1410A0CD0& other);   // 0x00000001410A0CD0
};

// 0x00000001410A0AC0
void sub_00000001410A0AC0(char* pThis, void* pOther)
{
    new (pOther) Callable_1410A0CD0(*(const Bound_1410A0CD0*)(pThis + 8));
}
