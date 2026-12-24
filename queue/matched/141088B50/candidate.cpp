// Written by port/gen2.py from the disassembly.

struct Event14108BA50;
struct Bound_14108BA50;
Event14108BA50* sub_000000014108BA50(Event14108BA50* pEvent, const Bound_14108BA50* pSource);   // 0x000000014108BA50

// 0x0000000141088B50
void sub_0000000141088B50(char* pThis, void* pOther)
{
    sub_000000014108BA50((Event14108BA50*)pOther, (const Bound_14108BA50*)(pThis + 8));
}
