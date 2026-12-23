// Written by port/gen2.py from the disassembly.

struct Event14111D640;
struct Bound_14111D640;
Event14111D640* sub_000000014111D640(Event14111D640* pEvent, const Bound_14111D640* pSource);   // 0x000000014111D640

// 0x000000014111D3C0
void sub_000000014111D3C0(char* pThis, void* pOther)
{
    sub_000000014111D640((Event14111D640*)pOther, (const Bound_14111D640*)(pThis + 8));
}
