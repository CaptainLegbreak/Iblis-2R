// Written by port/gen2.py from the disassembly.

struct Event1410FC100;
struct Source1410FC100;
Event1410FC100* sub_00000001410FC100(Event1410FC100* pEvent, const Source1410FC100* pSource);   // 0x00000001410FC100

// 0x00000001410FBA00
void sub_00000001410FBA00(char* pThis, void* pOther)
{
    sub_00000001410FC100((Event1410FC100*)pOther, (const Source1410FC100*)(pThis + 8));
}
