// Written by port/gen2.py from the disassembly.

struct Event14110F0F0;
struct Bound_14110F0F0;
Event14110F0F0* sub_000000014110F0F0(Event14110F0F0* pEvent, const Bound_14110F0F0* pSource);   // 0x000000014110F0F0

// 0x000000014110E0F0
void sub_000000014110E0F0(char* pThis, void* pOther)
{
    sub_000000014110F0F0((Event14110F0F0*)pOther, (const Bound_14110F0F0*)(pThis + 8));
}
