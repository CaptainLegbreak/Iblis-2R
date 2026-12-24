// Written by port/gen2.py from the disassembly.

struct Event1408E1EE0;
struct Bound_1408E1EE0;
Event1408E1EE0* sub_00000001408E1EE0(Event1408E1EE0* pEvent, Bound_1408E1EE0* pSource);   // 0x00000001408E1EE0

// 0x00000001408E1CD0
void sub_00000001408E1CD0(char* pThis, void* pOther)
{
    sub_00000001408E1EE0((Event1408E1EE0*)pOther, (Bound_1408E1EE0*)(pThis + 8));
}
