// Written by port/gen2.py from the disassembly.

#include <new>

struct Bound_141125480;
struct Callable_141125480
{
    Callable_141125480(const Bound_141125480& other);   // 0x0000000141125480
};

// 0x0000000141125170
void sub_0000000141125170(char* pThis, void* pOther)
{
    new (pOther) Callable_141125480(*(const Bound_141125480*)(pThis + 8));
}
