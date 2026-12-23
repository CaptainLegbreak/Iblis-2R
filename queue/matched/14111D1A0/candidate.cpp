// Written by port/gen2.py from the disassembly.

struct Event14111D6B0;
struct Bound_14111D6B0;
Event14111D6B0* sub_000000014111D6B0(Event14111D6B0* pEvent, const Bound_14111D6B0* pSource);   // 0x000000014111D6B0

// 0x000000014111D1A0
void sub_000000014111D1A0(char* pThis, void* pOther)
{
    sub_000000014111D6B0((Event14111D6B0*)pOther, (const Bound_14111D6B0*)(pThis + 8));
}
