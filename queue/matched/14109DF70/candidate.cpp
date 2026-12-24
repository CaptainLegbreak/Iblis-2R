// Written by port/gen2.py from the disassembly.

struct Event14109E530;
struct Source_14109E530;
Event14109E530* sub_000000014109E530(Event14109E530* pEvent, const Source_14109E530* pSource);   // 0x000000014109E530

// 0x000000014109DF70
void sub_000000014109DF70(char* pThis, void* pOther)
{
    sub_000000014109E530((Event14109E530*)pOther, (const Source_14109E530*)(pThis + 8));
}
