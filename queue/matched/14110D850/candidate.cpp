// Written by port/gen2.py from the disassembly.

struct Event14110F740;
struct Bound_14110F740;
Event14110F740* sub_000000014110F740(Event14110F740* pEvent, const Bound_14110F740* pSource);   // 0x000000014110F740

// 0x000000014110D850
void sub_000000014110D850(char* pThis, void* pOther)
{
    sub_000000014110F740((Event14110F740*)pOther, (const Bound_14110F740*)(pThis + 8));
}
