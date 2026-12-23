// Written by port/gen2.py from the disassembly.

struct Event1413B0C70;
struct Bound_1413B0C70;
Event1413B0C70* sub_00000001413B0C70(Event1413B0C70* pEvent, Bound_1413B0C70* pSource);   // 0x00000001413B0C70

// 0x00000001413B0A30
void sub_00000001413B0A30(char* pThis, void* pOther)
{
    sub_00000001413B0C70((Event1413B0C70*)pOther, (Bound_1413B0C70*)(pThis + 8));
}
