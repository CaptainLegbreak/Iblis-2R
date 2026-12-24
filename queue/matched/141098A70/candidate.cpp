// Written by port/gen2.py from the disassembly.

struct Event141098F80;
struct Bound_141098F80;
Event141098F80* sub_0000000141098F80(Event141098F80* pEvent, const Bound_141098F80* pSource);   // 0x0000000141098F80

// 0x0000000141098A70
void sub_0000000141098A70(char* pThis, void* pOther)
{
    sub_0000000141098F80((Event141098F80*)pOther, (const Bound_141098F80*)(pThis + 8));
}
