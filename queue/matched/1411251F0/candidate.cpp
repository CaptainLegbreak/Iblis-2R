// Written by port/gen2.py from the disassembly.

#include <new>

struct Bound_141125400;
struct Callable_141125400
{
    Callable_141125400(const Bound_141125400& other);   // 0x0000000141125400
};

// 0x00000001411251F0
void sub_00000001411251F0(char* pThis, void* pOther)
{
    new (pOther) Callable_141125400(*(const Bound_141125400*)(pThis + 8));
}
