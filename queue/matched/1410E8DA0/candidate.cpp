// Written by port/gen2.py from the disassembly.

struct Event1410E8E40;
struct Bound_1410E8E40;
Event1410E8E40* sub_00000001410E8E40(Event1410E8E40* pEvent, const Bound_1410E8E40* pSource);   // 0x00000001410E8E40

// 0x00000001410E8DA0
void sub_00000001410E8DA0(char* pThis, void* pOther)
{
    sub_00000001410E8E40((Event1410E8E40*)pOther, (const Bound_1410E8E40*)(pThis + 8));
}
