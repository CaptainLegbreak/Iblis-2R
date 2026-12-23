// Written by port/gen2.py from the disassembly.

struct Event1410FABE0;
struct Bound_1410FABE0;
Event1410FABE0* sub_00000001410FABE0(Event1410FABE0* pEvent, const Bound_1410FABE0* pSource);   // 0x00000001410FABE0

// 0x00000001410FAB20
void sub_00000001410FAB20(char* pThis, void* pOther)
{
    sub_00000001410FABE0((Event1410FABE0*)pOther, (const Bound_1410FABE0*)(pThis + 8));
}
