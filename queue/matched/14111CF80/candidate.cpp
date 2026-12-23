// Written by port/gen2.py from the disassembly.

struct Event14111D750;
struct Bound_14111D750;
Event14111D750* sub_000000014111D750(Event14111D750* pEvent, const Bound_14111D750* pSource);   // 0x000000014111D750

// 0x000000014111CF80
void sub_000000014111CF80(char* pThis, void* pOther)
{
    sub_000000014111D750((Event14111D750*)pOther, (const Bound_14111D750*)(pThis + 8));
}
