// Written by port/gen2.py from the disassembly.

struct Event_1410E8EB0;
struct Source_1410E8EB0;
Event_1410E8EB0* sub_00000001410E8EB0(Event_1410E8EB0* pEvent, const Source_1410E8EB0* pSource);   // 0x00000001410E8EB0

// 0x00000001410E8CA0
void sub_00000001410E8CA0(char* pThis, void* pOther)
{
    sub_00000001410E8EB0((Event_1410E8EB0*)pOther, (const Source_1410E8EB0*)(pThis + 8));
}
