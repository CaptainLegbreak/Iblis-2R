// Written by port/gen2.py from the disassembly.

struct Event140C60730;
struct Source140C60730;
Event140C60730* sub_0000000140C60730(Event140C60730* pEvent, const Source140C60730* pSource);   // 0x0000000140C60730

// 0x0000000140C60620
void sub_0000000140C60620(char* pThis, void* pOther)
{
    sub_0000000140C60730((Event140C60730*)pOther, (const Source140C60730*)(pThis + 8));
}
