// Written by port/gen2.py from the disassembly.

struct Event14109B730;
struct Source_14109B730;
Event14109B730* sub_000000014109B730(Event14109B730* pEvent, const Source_14109B730* pSource);   // 0x000000014109B730

// 0x000000014109B5C0
void sub_000000014109B5C0(char* pThis, void* pOther)
{
    sub_000000014109B730((Event14109B730*)pOther, (const Source_14109B730*)(pThis + 8));
}
