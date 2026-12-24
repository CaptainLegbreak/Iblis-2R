// Written by port/gen2.py from the disassembly.

struct Event1410739B0;
struct Source_1410739B0;
Event1410739B0* sub_00000001410739B0(Event1410739B0* pEvent, const Source_1410739B0* pSource);   // 0x00000001410739B0

// 0x00000001410737C0
void sub_00000001410737C0(char* pThis, void* pOther)
{
    sub_00000001410739B0((Event1410739B0*)pOther, (const Source_1410739B0*)(pThis + 8));
}
