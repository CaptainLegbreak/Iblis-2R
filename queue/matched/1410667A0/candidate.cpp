// Written by port/gen2.py from the disassembly.

struct Event141066B60;
struct Source_141066B60;
Event141066B60* sub_0000000141066B60(Event141066B60* pEvent, const Source_141066B60* pSource);   // 0x0000000141066B60

// 0x00000001410667A0
void sub_00000001410667A0(char* pThis, void* pOther)
{
    sub_0000000141066B60((Event141066B60*)pOther, (const Source_141066B60*)(pThis + 8));
}
