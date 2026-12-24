// Written by port/gen2.py from the disassembly.

struct Event14108B4C0;
struct Bound_14108B4C0;
Event14108B4C0* sub_000000014108B4C0(Event14108B4C0* pEvent, const Bound_14108B4C0* pSource);   // 0x000000014108B4C0

// 0x00000001410892E0
void sub_00000001410892E0(char* pThis, void* pOther)
{
    sub_000000014108B4C0((Event14108B4C0*)pOther, (const Bound_14108B4C0*)(pThis + 8));
}
