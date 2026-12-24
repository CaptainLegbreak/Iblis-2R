// Written by port/gen2.py from the disassembly.

struct Event1412DDC80;
struct Bound_1412DDC80;
Event1412DDC80* sub_00000001412DDC80(Event1412DDC80* pEvent, const Bound_1412DDC80* pSource);   // 0x00000001412DDC80

// 0x00000001412DD640
void sub_00000001412DD640(char* pThis, void* pOther)
{
    sub_00000001412DDC80((Event1412DDC80*)pOther, (const Bound_1412DDC80*)(pThis + 8));
}
