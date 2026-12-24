// Written by port/gen2.py from the disassembly.

struct Event14108BB70;
struct Bound_14108BB70;
Event14108BB70* sub_000000014108BB70(Event14108BB70* pEvent, const Bound_14108BB70* pSource);   // 0x000000014108BB70

// 0x00000001410889F0
void sub_00000001410889F0(char* pThis, void* pOther)
{
    sub_000000014108BB70((Event14108BB70*)pOther, (const Bound_14108BB70*)(pThis + 8));
}
