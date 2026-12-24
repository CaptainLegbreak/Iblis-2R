// Written by port/gen2.py from the disassembly.

struct Event141068D20;
struct Source1410ED000;
Event141068D20* sub_0000000141068D20(Event141068D20* pEvent, const Source1410ED000* pSource);   // 0x0000000141068D20

// 0x0000000141068C80
void sub_0000000141068C80(char* pThis, void* pOther)
{
    sub_0000000141068D20((Event141068D20*)pOther, (const Source1410ED000*)(pThis + 8));
}
