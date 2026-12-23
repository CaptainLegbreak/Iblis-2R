// Written by port/gen2.py from the disassembly.

struct Event14110FA70;
struct Bound_14110FA70;
Event14110FA70* sub_000000014110FA70(Event14110FA70* pEvent, const Bound_14110FA70* pSource);   // 0x000000014110FA70

// 0x000000014110D400
void sub_000000014110D400(char* pThis, void* pOther)
{
    sub_000000014110FA70((Event14110FA70*)pOther, (const Bound_14110FA70*)(pThis + 8));
}
