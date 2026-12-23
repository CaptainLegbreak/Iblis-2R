// Written by port/gen2.py from the disassembly.

struct Event14111FE60;
struct Source_14111FE60;
Event14111FE60* sub_000000014111FE60(Event14111FE60* pEvent, const Source_14111FE60* pSource);   // 0x000000014111FE60

// 0x000000014111FCF0
void sub_000000014111FCF0(char* pThis, void* pOther)
{
    sub_000000014111FE60((Event14111FE60*)pOther, (const Source_14111FE60*)(pThis + 8));
}
