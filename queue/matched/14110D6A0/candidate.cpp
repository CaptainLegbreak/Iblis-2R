// Written by port/gen2.py from the disassembly.

struct Event14110F8A0;
struct Bound_14110F8A0;
Event14110F8A0* sub_000000014110F8A0(Event14110F8A0* pEvent, const Bound_14110F8A0* pSource);   // 0x000000014110F8A0

// 0x000000014110D6A0
void sub_000000014110D6A0(char* pThis, void* pOther)
{
    sub_000000014110F8A0((Event14110F8A0*)pOther, (const Bound_14110F8A0*)(pThis + 8));
}
