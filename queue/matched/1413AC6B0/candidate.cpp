// Written by port/gen2.py from the disassembly.

struct Event1413AC790;
struct Bound_1413AC790;
Event1413AC790* sub_00000001413AC790(Event1413AC790* pEvent, const Bound_1413AC790* pSource);   // 0x00000001413AC790

// 0x00000001413AC6B0
void sub_00000001413AC6B0(char* pThis, void* pOther)
{
    sub_00000001413AC790((Event1413AC790*)pOther, (const Bound_1413AC790*)(pThis + 8));
}
