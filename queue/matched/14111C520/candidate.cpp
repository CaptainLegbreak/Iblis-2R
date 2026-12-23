// Written by port/gen2.py from the disassembly.

struct Event14111D9F0;
struct Bound_14111D9F0;
Event14111D9F0* sub_000000014111D9F0(Event14111D9F0* pEvent, const Bound_14111D9F0* pSource);   // 0x000000014111D9F0

// 0x000000014111C520
void sub_000000014111C520(char* pThis, void* pOther)
{
    sub_000000014111D9F0((Event14111D9F0*)pOther, (const Bound_14111D9F0*)(pThis + 8));
}
