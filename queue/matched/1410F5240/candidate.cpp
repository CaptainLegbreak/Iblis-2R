// Written by port/gen2.py from the disassembly.

struct Event_1410F5430;
struct Source_1410F5430;
Event_1410F5430* sub_00000001410F5430(Event_1410F5430* pEvent, const Source_1410F5430* pSource);   // 0x00000001410F5430

// 0x00000001410F5240
void sub_00000001410F5240(char* pThis, void* pOther)
{
    sub_00000001410F5430((Event_1410F5430*)pOther, (const Source_1410F5430*)(pThis + 8));
}
