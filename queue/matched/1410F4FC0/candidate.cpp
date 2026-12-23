// Written by port/gen2.py from the disassembly.

struct Event_1410F54E0;
struct Source_1410F54E0;
Event_1410F54E0* sub_00000001410F54E0(Event_1410F54E0* pEvent, const Source_1410F54E0* pSource);   // 0x00000001410F54E0

// 0x00000001410F4FC0
void sub_00000001410F4FC0(char* pThis, void* pOther)
{
    sub_00000001410F54E0((Event_1410F54E0*)pOther, (const Source_1410F54E0*)(pThis + 8));
}
