// Written by port/gen2.py from the disassembly.

struct Event1408E1EE0;
struct Bound_1408E1EE0;
Event1408E1EE0* sub_0000000140884CB0(Event1408E1EE0* pEvent, Bound_1408E1EE0* pSource);   // 0x0000000140884CB0

// 0x0000000140884900
void sub_0000000140884900(char* pThis, void* pOther)
{
    sub_0000000140884CB0((Event1408E1EE0*)pOther, (Bound_1408E1EE0*)(pThis + 8));
}
