// Written by port/gen2.py from the disassembly.

struct Event14108B7C0;
struct Bound_14108B7C0;
Event14108B7C0* sub_000000014108B7C0(Event14108B7C0* pEvent, const Bound_14108B7C0* pSource);   // 0x000000014108B7C0

// 0x0000000141088EC0
void sub_0000000141088EC0(char* pThis, void* pOther)
{
    sub_000000014108B7C0((Event14108B7C0*)pOther, (const Bound_14108B7C0*)(pThis + 8));
}
