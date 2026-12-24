// Written by port/gen2.py from the disassembly.

struct Event_141068DA0;
struct Source_141068DA0;
Event_141068DA0* sub_0000000141068DA0(Event_141068DA0* pEvent, const Source_141068DA0* pSource);   // 0x0000000141068DA0

// 0x0000000141068B00
void sub_0000000141068B00(char* pThis, void* pOther)
{
    sub_0000000141068DA0((Event_141068DA0*)pOther, (const Source_141068DA0*)(pThis + 8));
}
