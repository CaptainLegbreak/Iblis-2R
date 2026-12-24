// Written by port/gen2.py from the disassembly.

#include <new>

struct Bound_1410A0D50;
struct Callable_1410A0D50
{
    Callable_1410A0D50(const Bound_1410A0D50& other);   // 0x00000001410A0D50
};

// 0x00000001410A0A40
void sub_00000001410A0A40(char* pThis, void* pOther)
{
    new (pOther) Callable_1410A0D50(*(const Bound_1410A0D50*)(pThis + 8));
}
