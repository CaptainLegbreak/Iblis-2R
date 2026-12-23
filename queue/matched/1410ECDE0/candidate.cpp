// Written by port/gen2.py from the disassembly.

struct Event_1410ED080;
struct Source_1410ED080;
Event_1410ED080* sub_00000001410ED080(Event_1410ED080* pEvent, const Source_1410ED080* pSource);   // 0x00000001410ED080

// 0x00000001410ECDE0
void sub_00000001410ECDE0(char* pThis, void* pOther)
{
    sub_00000001410ED080((Event_1410ED080*)pOther, (const Source_1410ED080*)(pThis + 8));
}
