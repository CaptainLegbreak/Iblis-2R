// Written by port/gen2.py from the disassembly.

struct Event14110FA00;
struct Bound_14110FA00;
Event14110FA00* sub_000000014110FA00(Event14110FA00* pEvent, const Bound_14110FA00* pSource);   // 0x000000014110FA00

// 0x000000014110D4F0
void sub_000000014110D4F0(char* pThis, void* pOther)
{
    sub_000000014110FA00((Event14110FA00*)pOther, (const Bound_14110FA00*)(pThis + 8));
}
