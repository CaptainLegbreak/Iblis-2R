// Written by port/gen2.py from the disassembly.

struct Event14007EFF0;
struct Bound_14007EFF0;
Event14007EFF0* sub_000000014007EFF0(Event14007EFF0* pEvent, Bound_14007EFF0* pSource);   // 0x000000014007EFF0

// 0x000000014007EF10
void sub_000000014007EF10(char* pThis, void* pOther)
{
    sub_000000014007EFF0((Event14007EFF0*)pOther, (Bound_14007EFF0*)(pThis + 8));
}
