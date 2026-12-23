// Written by port/gen2.py from the disassembly.

struct Event_1410FAC60;
struct Bound_1410FAC60;
Event_1410FAC60* sub_00000001410FAC60(Event_1410FAC60* pEvent, const Bound_1410FAC60* pSource);   // 0x00000001410FAC60

// 0x00000001410FAA40
void sub_00000001410FAA40(char* pThis, void* pOther)
{
    sub_00000001410FAC60((Event_1410FAC60*)pOther, (const Bound_1410FAC60*)(pThis + 8));
}
