// Written by port/gen2.py from the disassembly.

struct Event14111D980;
struct Source14111D980;
Event14111D980* sub_000000014111D980(Event14111D980* pEvent, const Source14111D980* pSource);   // 0x000000014111D980

// 0x000000014111C760
void sub_000000014111C760(char* pThis, void* pOther)
{
    sub_000000014111D980((Event14111D980*)pOther, (const Source14111D980*)(pThis + 8));
}
