// Written by port/gen2.py from the disassembly.

struct Event14090E7A0;
struct Bound_14090E7A0;
Event14090E7A0* sub_000000014090E7A0(Event14090E7A0* pEvent, Bound_14090E7A0* pSource);   // 0x000000014090E7A0

// 0x000000014090E5D0
void sub_000000014090E5D0(char* pThis, void* pOther)
{
    sub_000000014090E7A0((Event14090E7A0*)pOther, (Bound_14090E7A0*)(pThis + 8));
}
