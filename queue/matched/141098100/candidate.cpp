// Written by port/gen2.py from the disassembly.

struct Event1410991D0;
struct Bound_1410991D0;
Event1410991D0* sub_00000001410991D0(Event1410991D0* pEvent, const Bound_1410991D0* pSource);   // 0x00000001410991D0

// 0x0000000141098100
void sub_0000000141098100(char* pThis, void* pOther)
{
    sub_00000001410991D0((Event1410991D0*)pOther, (const Bound_1410991D0*)(pThis + 8));
}
