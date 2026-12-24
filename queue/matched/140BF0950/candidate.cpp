// Written by port/gen2.py from the disassembly.

struct Event140BF0C30;
struct Bound_140BF0C30;
Event140BF0C30* sub_0000000140BF0C30(Event140BF0C30* pEvent, const Bound_140BF0C30* pSource);   // 0x0000000140BF0C30

// 0x0000000140BF0950
void sub_0000000140BF0950(char* pThis, void* pOther)
{
    sub_0000000140BF0C30((Event140BF0C30*)pOther, (const Bound_140BF0C30*)(pThis + 8));
}
