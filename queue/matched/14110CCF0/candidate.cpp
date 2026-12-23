// Written by port/gen2.py from the disassembly.

struct Event14110FFC0;
struct Bound_14110FFC0;
Event14110FFC0* sub_000000014110FFC0(Event14110FFC0* pEvent, const Bound_14110FFC0* pSource);   // 0x000000014110FFC0

// 0x000000014110CCF0
void sub_000000014110CCF0(char* pThis, void* pOther)
{
    sub_000000014110FFC0((Event14110FFC0*)pOther, (const Bound_14110FFC0*)(pThis + 8));
}
