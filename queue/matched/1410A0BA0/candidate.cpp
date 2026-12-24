// Written by port/gen2.py from the disassembly.

struct Event1410A0C50;
struct Bound_1410A0C50;
Event1410A0C50* sub_00000001410A0C50(Event1410A0C50* pEvent, const Bound_1410A0C50* pSource);   // 0x00000001410A0C50

// 0x00000001410A0BA0
void sub_00000001410A0BA0(char* pThis, void* pOther)
{
    sub_00000001410A0C50((Event1410A0C50*)pOther, (const Bound_1410A0C50*)(pThis + 8));
}
