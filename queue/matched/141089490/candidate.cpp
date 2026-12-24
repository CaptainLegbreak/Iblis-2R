// Written by port/gen2.py from the disassembly.

struct Event14108B360;
struct Bound_14108B360;
Event14108B360* sub_000000014108B360(Event14108B360* pEvent, const Bound_14108B360* pSource);   // 0x000000014108B360

// 0x0000000141089490
void sub_0000000141089490(char* pThis, void* pOther)
{
    sub_000000014108B360((Event14108B360*)pOther, (const Bound_14108B360*)(pThis + 8));
}
