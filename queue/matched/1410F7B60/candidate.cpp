// Written by port/gen2.py from the disassembly.

struct Event1410F7D50;
struct Source_1410F7D50;
Event1410F7D50* sub_00000001410F7D50(Event1410F7D50* pEvent, const Source_1410F7D50* pSource);   // 0x00000001410F7D50

// 0x00000001410F7B60
void sub_00000001410F7B60(char* pThis, void* pOther)
{
    sub_00000001410F7D50((Event1410F7D50*)pOther, (const Source_1410F7D50*)(pThis + 8));
}
