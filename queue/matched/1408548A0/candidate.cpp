// Written by port/gen2.py from the disassembly.

struct Event140854A20;
struct Bound_140854A20;
Event140854A20* sub_0000000140854A20(Event140854A20* pEvent, Bound_140854A20* pSource);   // 0x0000000140854A20

// 0x00000001408548A0
void sub_00000001408548A0(char* pThis, void* pOther)
{
    sub_0000000140854A20((Event140854A20*)pOther, (Bound_140854A20*)(pThis + 8));
}
