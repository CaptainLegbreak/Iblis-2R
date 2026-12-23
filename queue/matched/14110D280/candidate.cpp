// Written by port/gen2.py from the disassembly.

struct Event14110FBA0;
struct Bound_14110FBA0;
Event14110FBA0* sub_000000014110FBA0(Event14110FBA0* pEvent, const Bound_14110FBA0* pSource);   // 0x000000014110FBA0

// 0x000000014110D280
void sub_000000014110D280(char* pThis, void* pOther)
{
    sub_000000014110FBA0((Event14110FBA0*)pOther, (const Bound_14110FBA0*)(pThis + 8));
}
