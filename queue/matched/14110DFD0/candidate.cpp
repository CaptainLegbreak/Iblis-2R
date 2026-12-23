// Written by port/gen2.py from the disassembly.

struct Event14110F1D0;
struct Bound_14110F1D0;
Event14110F1D0* sub_000000014110F1D0(Event14110F1D0* pEvent, const Bound_14110F1D0* pSource);   // 0x000000014110F1D0

// 0x000000014110DFD0
void sub_000000014110DFD0(char* pThis, void* pOther)
{
    sub_000000014110F1D0((Event14110F1D0*)pOther, (const Bound_14110F1D0*)(pThis + 8));
}
