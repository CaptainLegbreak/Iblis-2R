// Written by port/gen2.py from the disassembly.

struct Event14108AE60;
struct Bound_14108AE60;
Event14108AE60* sub_000000014108AE60(Event14108AE60* pEvent, const Bound_14108AE60* pSource);   // 0x000000014108AE60

// 0x0000000141089B50
void sub_0000000141089B50(char* pThis, void* pOther)
{
    sub_000000014108AE60((Event14108AE60*)pOther, (const Bound_14108AE60*)(pThis + 8));
}
