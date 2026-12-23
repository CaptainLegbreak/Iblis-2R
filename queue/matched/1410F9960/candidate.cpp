// Written by port/gen2.py from the disassembly.

struct Event1410F9CF0;
struct Bound_1410F9CF0;
Event1410F9CF0* sub_00000001410F9CF0(Event1410F9CF0* pEvent, const Bound_1410F9CF0* pSource);   // 0x00000001410F9CF0

// 0x00000001410F9960
void sub_00000001410F9960(char* pThis, void* pOther)
{
    sub_00000001410F9CF0((Event1410F9CF0*)pOther, (const Bound_1410F9CF0*)(pThis + 8));
}
