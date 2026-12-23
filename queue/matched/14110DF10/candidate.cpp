// Written by port/gen2.py from the disassembly.

struct Event14110F240;
struct Bound_14110F240;
Event14110F240* sub_000000014110F240(Event14110F240* pEvent, const Bound_14110F240* pSource);   // 0x000000014110F240

// 0x000000014110DF10
void sub_000000014110DF10(char* pThis, void* pOther)
{
    sub_000000014110F240((Event14110F240*)pOther, (const Bound_14110F240*)(pThis + 8));
}
