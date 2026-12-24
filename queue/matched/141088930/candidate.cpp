// Written by port/gen2.py from the disassembly.

struct Event14108BBE0;
struct Bound_14108BBE0;
Event14108BBE0* sub_000000014108BBE0(Event14108BBE0* pEvent, const Bound_14108BBE0* pSource);   // 0x000000014108BBE0

// 0x0000000141088930
void sub_0000000141088930(char* pThis, void* pOther)
{
    sub_000000014108BBE0((Event14108BBE0*)pOther, (const Bound_14108BBE0*)(pThis + 8));
}
