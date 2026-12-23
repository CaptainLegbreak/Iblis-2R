// Written by port/gen2.py from the disassembly.

struct Event14111DAF0;
struct Bound_14111DAF0;
Event14111DAF0* sub_000000014111DAF0(Event14111DAF0* pEvent, const Bound_14111DAF0* pSource);   // 0x000000014111DAF0

// 0x000000014111C1A0
void sub_000000014111C1A0(char* pThis, void* pOther)
{
    sub_000000014111DAF0((Event14111DAF0*)pOther, (const Bound_14111DAF0*)(pThis + 8));
}
