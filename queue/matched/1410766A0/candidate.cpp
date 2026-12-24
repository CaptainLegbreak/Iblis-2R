// Written by port/gen2.py from the disassembly.

struct Event_1410768C0;
struct Bound_1410768C0;
Event_1410768C0* sub_00000001410768C0(Event_1410768C0* pEvent, const Bound_1410768C0* pSource);   // 0x00000001410768C0

// 0x00000001410766A0
void sub_00000001410766A0(char* pThis, void* pOther)
{
    sub_00000001410768C0((Event_1410768C0*)pOther, (const Bound_1410768C0*)(pThis + 8));
}
