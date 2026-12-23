// Written by port/gen2.py from the disassembly.

struct Event14111D7F0;
struct Bound_14111D7F0;
Event14111D7F0* sub_000000014111D7F0(Event14111D7F0* pEvent, const Bound_14111D7F0* pSource);   // 0x000000014111D7F0

// 0x000000014111CD60
void sub_000000014111CD60(char* pThis, void* pOther)
{
    sub_000000014111D7F0((Event14111D7F0*)pOther, (const Bound_14111D7F0*)(pThis + 8));
}
