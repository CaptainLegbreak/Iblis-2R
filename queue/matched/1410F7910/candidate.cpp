// Written by port/gen2.py from the disassembly.

struct Callable_1410F7DD0;
struct Bound_1410F7DD0;
Callable_1410F7DD0* sub_00000001410F7DD0(Callable_1410F7DD0* pThis, const Bound_1410F7DD0* pFrom);   // 0x00000001410F7DD0

// 0x00000001410F7910
void sub_00000001410F7910(char* pThis, void* pOther)
{
    sub_00000001410F7DD0((Callable_1410F7DD0*)pOther, (const Bound_1410F7DD0*)(pThis + 8));
}
