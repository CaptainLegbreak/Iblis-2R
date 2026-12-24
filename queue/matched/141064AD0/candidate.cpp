// Written by port/gen2.py from the disassembly.

struct Event141064B70;
struct Bound_141064B70;
Event141064B70* sub_0000000141064B70(Event141064B70* pEvent, const Bound_141064B70* pSource);   // 0x0000000141064B70

// 0x0000000141064AD0
void sub_0000000141064AD0(char* pThis, void* pOther)
{
    sub_0000000141064B70((Event141064B70*)pOther, (const Bound_141064B70*)(pThis + 8));
}
