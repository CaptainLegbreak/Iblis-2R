// Written by port/gen2.py from the disassembly.

struct Event14108AD10;
struct Bound_14108AD10;
Event14108AD10* sub_000000014108AD10(Event14108AD10* pEvent, const Bound_14108AD10* pSource);   // 0x000000014108AD10

// 0x0000000141089D30
void sub_0000000141089D30(char* pThis, void* pOther)
{
    sub_000000014108AD10((Event14108AD10*)pOther, (const Bound_14108AD10*)(pThis + 8));
}
