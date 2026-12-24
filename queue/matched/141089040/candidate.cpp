// Written by port/gen2.py from the disassembly.

struct Event14108B690;
struct Bound_14108B690;
Event14108B690* sub_000000014108B690(Event14108B690* pEvent, const Bound_14108B690* pSource);   // 0x000000014108B690

// 0x0000000141089040
void sub_0000000141089040(char* pThis, void* pOther)
{
    sub_000000014108B690((Event14108B690*)pOther, (const Bound_14108B690*)(pThis + 8));
}
