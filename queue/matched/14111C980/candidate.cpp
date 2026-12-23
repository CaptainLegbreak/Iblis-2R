// Written by port/gen2.py from the disassembly.

struct Event14111D890;
struct Source14111D890;
Event14111D890* sub_000000014111D890(Event14111D890* pEvent, const Source14111D890* pSource);   // 0x000000014111D890

// 0x000000014111C980
void sub_000000014111C980(char* pThis, void* pOther)
{
    sub_000000014111D890((Event14111D890*)pOther, (const Source14111D890*)(pThis + 8));
}
