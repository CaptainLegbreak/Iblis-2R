// Written by port/gen2.py from the disassembly.

struct Event1412DDC10;
struct Bound_1412DDC10;
Event1412DDC10* sub_00000001412DDC10(Event1412DDC10* pEvent, const Bound_1412DDC10* pSource);   // 0x00000001412DDC10

// 0x00000001412DD6A0
void sub_00000001412DD6A0(char* pThis, void* pOther)
{
    sub_00000001412DDC10((Event1412DDC10*)pOther, (const Bound_1412DDC10*)(pThis + 8));
}
