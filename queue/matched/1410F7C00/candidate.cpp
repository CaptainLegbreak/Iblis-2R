// Written by port/gen2.py from the disassembly.

struct Callable_1410F7CC0;
struct Bound_1410F7CC0;
Callable_1410F7CC0* sub_00000001410F7CC0(Callable_1410F7CC0* pThis, const Bound_1410F7CC0* pBound);   // 0x00000001410F7CC0

// 0x00000001410F7C00
void sub_00000001410F7C00(char* pThis, void* pOther)
{
    sub_00000001410F7CC0((Callable_1410F7CC0*)pOther, (const Bound_1410F7CC0*)(pThis + 8));
}
