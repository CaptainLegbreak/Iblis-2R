// Written by port/gen2.py from the disassembly.

struct Event140C6C080;
struct Bound_140C6C080;
Event140C6C080* sub_0000000140C6C080(Event140C6C080* pEvent, const Bound_140C6C080* pSource);   // 0x0000000140C6C080

// 0x0000000140C6BDA0
void sub_0000000140C6BDA0(char* pThis, void* pOther)
{
    sub_0000000140C6C080((Event140C6C080*)pOther, (const Bound_140C6C080*)(pThis + 8));
}
