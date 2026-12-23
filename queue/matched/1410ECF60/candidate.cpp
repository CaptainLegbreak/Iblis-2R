// Written by port/gen2.py from the disassembly.

struct Event1410ED000;
struct Source1410ED000;
Event1410ED000* sub_00000001410ED000(Event1410ED000* pEvent, const Source1410ED000* pSource);   // 0x00000001410ED000

// 0x00000001410ECF60
void sub_00000001410ECF60(char* pThis, void* pOther)
{
    sub_00000001410ED000((Event1410ED000*)pOther, (const Source1410ED000*)(pThis + 8));
}
