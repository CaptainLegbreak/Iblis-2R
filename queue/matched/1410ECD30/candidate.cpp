// Written by port/gen2.py from the disassembly.

struct Event_1410ED130;
struct Source_1410ED130;
Event_1410ED130* sub_00000001410ED130(Event_1410ED130* pEvent, const Source_1410ED130* pSource);   // 0x00000001410ED130

// 0x00000001410ECD30
void sub_00000001410ECD30(char* pThis, void* pOther)
{
    sub_00000001410ED130((Event_1410ED130*)pOther, (const Source_1410ED130*)(pThis + 8));
}
