// Written by port/gen2.py from the disassembly.

struct Event14108B620;
struct Bound_14108B620;
Event14108B620* sub_000000014108B620(Event14108B620* pEvent, const Bound_14108B620* pSource);   // 0x000000014108B620

// 0x0000000141089130
void sub_0000000141089130(char* pThis, void* pOther)
{
    sub_000000014108B620((Event14108B620*)pOther, (const Bound_14108B620*)(pThis + 8));
}
