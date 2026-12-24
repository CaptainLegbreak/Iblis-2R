// Written by port/gen2.py from the disassembly.

struct Event141075A70;
struct Source1410F9E10;
Event141075A70* sub_0000000141075A70(Event141075A70* pEvent, const Source1410F9E10* pSource);   // 0x0000000141075A70

// 0x0000000141075420
void sub_0000000141075420(char* pThis, void* pOther)
{
    sub_0000000141075A70((Event141075A70*)pOther, (const Source1410F9E10*)(pThis + 8));
}
