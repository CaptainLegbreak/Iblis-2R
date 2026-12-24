// Written by port/gen2.py from the disassembly.

struct Event140BF0B50;
struct Bound_140BF0B50;
Event140BF0B50* sub_0000000140BF0B50(Event140BF0B50* pEvent, const Bound_140BF0B50* pSource);   // 0x0000000140BF0B50

// 0x0000000140BF0A10
void sub_0000000140BF0A10(char* pThis, void* pOther)
{
    sub_0000000140BF0B50((Event140BF0B50*)pOther, (const Bound_140BF0B50*)(pThis + 8));
}
