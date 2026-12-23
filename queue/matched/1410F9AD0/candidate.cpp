// Written by port/gen2.py from the disassembly.

struct Event1410F9BD0;
struct Bound_1410F9BD0;
Event1410F9BD0* sub_00000001410F9BD0(Event1410F9BD0* pEvent, const Bound_1410F9BD0* pSource);   // 0x00000001410F9BD0

// 0x00000001410F9AD0
void sub_00000001410F9AD0(char* pThis, void* pOther)
{
    sub_00000001410F9BD0((Event1410F9BD0*)pOther, (const Bound_1410F9BD0*)(pThis + 8));
}
