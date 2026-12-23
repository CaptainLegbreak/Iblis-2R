// Written by port/gen2.py from the disassembly.

struct Event14136C4C0;
struct Bound_14136C4C0;
Event14136C4C0* sub_000000014136C4C0(Event14136C4C0* pEvent, const Bound_14136C4C0* pSource);   // 0x000000014136C4C0

// 0x000000014136BEA0
void sub_000000014136BEA0(char* pThis, void* pOther)
{
    sub_000000014136C4C0((Event14136C4C0*)pOther, (const Bound_14136C4C0*)(pThis + 8));
}
