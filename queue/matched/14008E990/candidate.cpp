// Written by port/gen2.py from the disassembly.

struct Event14008EA70;
struct Bound_14008EA70;
Event14008EA70* sub_000000014008EA70(Event14008EA70* pEvent, Bound_14008EA70* pSource);   // 0x000000014008EA70

// 0x000000014008E990
void sub_000000014008E990(char* pThis, void* pOther)
{
    sub_000000014008EA70((Event14008EA70*)pOther, (Bound_14008EA70*)(pThis + 8));
}
