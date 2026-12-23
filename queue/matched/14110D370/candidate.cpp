// Written by port/gen2.py from the disassembly.

struct Event14110FB20;
struct Bound_14110FB20;
Event14110FB20* sub_000000014110FB20(Event14110FB20* pEvent, const Bound_14110FB20* pSource);   // 0x000000014110FB20

// 0x000000014110D370
void sub_000000014110D370(char* pThis, void* pOther)
{
    sub_000000014110FB20((Event14110FB20*)pOther, (const Bound_14110FB20*)(pThis + 8));
}
