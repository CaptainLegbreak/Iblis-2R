// Written by port/gen2.py from the disassembly.

struct Event14109E440;
struct Source_14109E440;
Event14109E440* sub_000000014109E440(Event14109E440* pEvent, const Source_14109E440* pSource);   // 0x000000014109E440

// 0x000000014109E040
void sub_000000014109E040(char* pThis, void* pOther)
{
    sub_000000014109E440((Event14109E440*)pOther, (const Source_14109E440*)(pThis + 8));
}
