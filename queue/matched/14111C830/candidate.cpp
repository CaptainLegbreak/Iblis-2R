// Written by port/gen2.py from the disassembly.

struct Event14111D900;
struct Bound_14111D900;
Event14111D900* sub_000000014111D900(Event14111D900* pEvent, const Bound_14111D900* pSource);   // 0x000000014111D900

// 0x000000014111C830
void sub_000000014111C830(char* pThis, void* pOther)
{
    sub_000000014111D900((Event14111D900*)pOther, (const Bound_14111D900*)(pThis + 8));
}
