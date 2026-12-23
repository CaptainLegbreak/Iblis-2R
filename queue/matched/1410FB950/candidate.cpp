// Written by port/gen2.py from the disassembly.

struct Event1410FC170;
struct Source1410FC170;
Event1410FC170* sub_00000001410FC170(Event1410FC170* pEvent, const Source1410FC170* pSource);   // 0x00000001410FC170

// 0x00000001410FB950
void sub_00000001410FB950(char* pThis, void* pOther)
{
    sub_00000001410FC170((Event1410FC170*)pOther, (const Source1410FC170*)(pThis + 8));
}
