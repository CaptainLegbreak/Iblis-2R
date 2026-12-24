// Written by port/gen2.py from the disassembly.

struct Event14108AD80;
struct Bound_14108AD80;
Event14108AD80* sub_000000014108AD80(Event14108AD80* pEvent, const Bound_14108AD80* pSource);   // 0x000000014108AD80

// 0x0000000141089CB0
void sub_0000000141089CB0(char* pThis, void* pOther)
{
    sub_000000014108AD80((Event14108AD80*)pOther, (const Bound_14108AD80*)(pThis + 8));
}
