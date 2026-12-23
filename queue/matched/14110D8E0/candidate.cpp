// Written by port/gen2.py from the disassembly.

struct Event14110F680;
struct Bound_14110F680;
Event14110F680* sub_000000014110F680(Event14110F680* pEvent, const Bound_14110F680* pSource);   // 0x000000014110F680

// 0x000000014110D8E0
void sub_000000014110D8E0(char* pThis, void* pOther)
{
    sub_000000014110F680((Event14110F680*)pOther, (const Bound_14110F680*)(pThis + 8));
}
