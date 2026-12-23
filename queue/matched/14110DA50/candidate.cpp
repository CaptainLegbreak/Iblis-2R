// Written by port/gen2.py from the disassembly.

struct Event14110F5E0;
struct Bound_14110F5E0;
Event14110F5E0* sub_000000014110F5E0(Event14110F5E0* pEvent, const Bound_14110F5E0* pSource);   // 0x000000014110F5E0

// 0x000000014110DA50
void sub_000000014110DA50(char* pThis, void* pOther)
{
    sub_000000014110F5E0((Event14110F5E0*)pOther, (const Bound_14110F5E0*)(pThis + 8));
}
