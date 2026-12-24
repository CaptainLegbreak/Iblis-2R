// Written by port/gen2.py from the disassembly.

struct Event14108B190;
struct Bound_14108B190;
Event14108B190* sub_000000014108B190(Event14108B190* pEvent, const Bound_14108B190* pSource);   // 0x000000014108B190

// 0x0000000141089760
void sub_0000000141089760(char* pThis, void* pOther)
{
    sub_000000014108B190((Event14108B190*)pOther, (const Bound_14108B190*)(pThis + 8));
}
