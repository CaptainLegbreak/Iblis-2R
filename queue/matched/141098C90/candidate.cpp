// Written by port/gen2.py from the disassembly.

struct Event141098F10;
struct Bound_141098F10;
Event141098F10* sub_0000000141098F10(Event141098F10* pEvent, const Bound_141098F10* pSource);   // 0x0000000141098F10

// 0x0000000141098C90
void sub_0000000141098C90(char* pThis, void* pOther)
{
    sub_0000000141098F10((Event141098F10*)pOther, (const Bound_141098F10*)(pThis + 8));
}
