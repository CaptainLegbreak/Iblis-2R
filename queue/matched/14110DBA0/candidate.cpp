// Written by port/gen2.py from the disassembly.

struct Event14110F4C0;
struct Bound_14110F4C0;
Event14110F4C0* sub_000000014110F4C0(Event14110F4C0* pEvent, const Bound_14110F4C0* pSource);   // 0x000000014110F4C0

// 0x000000014110DBA0
void sub_000000014110DBA0(char* pThis, void* pOther)
{
    sub_000000014110F4C0((Event14110F4C0*)pOther, (const Bound_14110F4C0*)(pThis + 8));
}
