// Written by port/gen2.py from the disassembly.

struct Event14109E330;
struct Source_14109E330;
Event14109E330* sub_000000014109E330(Event14109E330* pEvent, const Source_14109E330* pSource);   // 0x000000014109E330

// 0x000000014109E260
void sub_000000014109E260(char* pThis, void* pOther)
{
    sub_000000014109E330((Event14109E330*)pOther, (const Source_14109E330*)(pThis + 8));
}
