// Written by port/gen2.py from the disassembly.

struct Event14108B060;
struct Bound_14108B060;
Event14108B060* sub_000000014108B060(Event14108B060* pEvent, const Bound_14108B060* pSource);   // 0x000000014108B060

// 0x00000001410898C0
void sub_00000001410898C0(char* pThis, void* pOther)
{
    sub_000000014108B060((Event14108B060*)pOther, (const Bound_14108B060*)(pThis + 8));
}
