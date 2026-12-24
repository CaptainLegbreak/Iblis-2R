// Written by port/gen2.py from the disassembly.

struct Event14108B740;
struct Bound_14108B740;
Event14108B740* sub_000000014108B740(Event14108B740* pEvent, const Bound_14108B740* pSource);   // 0x000000014108B740

// 0x0000000141088FB0
void sub_0000000141088FB0(char* pThis, void* pOther)
{
    sub_000000014108B740((Event14108B740*)pOther, (const Bound_14108B740*)(pThis + 8));
}
