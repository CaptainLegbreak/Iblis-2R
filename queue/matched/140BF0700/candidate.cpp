// Written by port/gen2.py from the disassembly.

struct Event140BF0CB0;
struct Bound_140BF0CB0;
Event140BF0CB0* sub_0000000140BF0CB0(Event140BF0CB0* pEvent, const Bound_140BF0CB0* pSource);   // 0x0000000140BF0CB0

// 0x0000000140BF0700
void sub_0000000140BF0700(char* pThis, void* pOther)
{
    sub_0000000140BF0CB0((Event140BF0CB0*)pOther, (const Bound_140BF0CB0*)(pThis + 8));
}
