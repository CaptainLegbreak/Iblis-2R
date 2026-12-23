// Written by port/gen2.py from the disassembly.

struct Event14111DC80;
struct Source14111DC80;
Event14111DC80* sub_000000014111DC80(Event14111DC80* pEvent, const Source14111DC80* pSource);   // 0x000000014111DC80

// 0x000000014111B820
void sub_000000014111B820(char* pThis, void* pOther)
{
    sub_000000014111DC80((Event14111DC80*)pOther, (const Source14111DC80*)(pThis + 8));
}
