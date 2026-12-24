// Written by port/gen2.py from the disassembly.

struct Event141099020;
struct Bound_141099020;
Event141099020* sub_0000000141099020(Event141099020* pEvent, const Bound_141099020* pSource);   // 0x0000000141099020

// 0x0000000141098850
void sub_0000000141098850(char* pThis, void* pOther)
{
    sub_0000000141099020((Event141099020*)pOther, (const Bound_141099020*)(pThis + 8));
}
