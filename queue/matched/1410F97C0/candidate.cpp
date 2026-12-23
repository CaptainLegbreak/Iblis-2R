// Written by port/gen2.py from the disassembly.

struct Event1410F9E10;
struct Source1410F9E10;
Event1410F9E10* sub_00000001410F9E10(Event1410F9E10* pEvent, const Source1410F9E10* pSource);   // 0x00000001410F9E10

// 0x00000001410F97C0
void sub_00000001410F97C0(char* pThis, void* pOther)
{
    sub_00000001410F9E10((Event1410F9E10*)pOther, (const Source1410F9E10*)(pThis + 8));
}
