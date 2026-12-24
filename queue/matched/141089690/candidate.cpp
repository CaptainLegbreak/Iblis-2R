// Written by port/gen2.py from the disassembly.

struct Event14108B200;
struct Bound_14108B200;
Event14108B200* sub_000000014108B200(Event14108B200* pEvent, const Bound_14108B200* pSource);   // 0x000000014108B200

// 0x0000000141089690
void sub_0000000141089690(char* pThis, void* pOther)
{
    sub_000000014108B200((Event14108B200*)pOther, (const Bound_14108B200*)(pThis + 8));
}
