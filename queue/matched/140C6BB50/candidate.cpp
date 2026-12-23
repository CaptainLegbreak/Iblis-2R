// Written by port/gen2.py from the disassembly.

struct Event140C6C100;
struct Bound_140C6C100;
Event140C6C100* sub_0000000140C6C100(Event140C6C100* pEvent, const Bound_140C6C100* pSource);   // 0x0000000140C6C100

// 0x0000000140C6BB50
void sub_0000000140C6BB50(char* pThis, void* pOther)
{
    sub_0000000140C6C100((Event140C6C100*)pOther, (const Bound_140C6C100*)(pThis + 8));
}
