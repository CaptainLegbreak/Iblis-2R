// Written by port/gen2.py from the disassembly.

struct Event14108B2A0;
struct Bound_14108B2A0;
Event14108B2A0* sub_000000014108B2A0(Event14108B2A0* pEvent, const Bound_14108B2A0* pSource);   // 0x000000014108B2A0

// 0x0000000141089520
void sub_0000000141089520(char* pThis, void* pOther)
{
    sub_000000014108B2A0((Event14108B2A0*)pOther, (const Bound_14108B2A0*)(pThis + 8));
}
