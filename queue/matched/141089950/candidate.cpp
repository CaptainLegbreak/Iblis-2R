// Written by port/gen2.py from the disassembly.

struct Event14108AFB0;
struct Bound_14108AFB0;
Event14108AFB0* sub_000000014108AFB0(Event14108AFB0* pEvent, const Bound_14108AFB0* pSource);   // 0x000000014108AFB0

// 0x0000000141089950
void sub_0000000141089950(char* pThis, void* pOther)
{
    sub_000000014108AFB0((Event14108AFB0*)pOther, (const Bound_14108AFB0*)(pThis + 8));
}
