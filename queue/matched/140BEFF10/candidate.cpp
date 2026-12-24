// Written by port/gen2.py from the disassembly.

struct Event140BF0EA0;
struct Bound_140BF0EA0;
Event140BF0EA0* sub_0000000140BF0EA0(Event140BF0EA0* pEvent, const Bound_140BF0EA0* pSource);   // 0x0000000140BF0EA0

// 0x0000000140BEFF10
void sub_0000000140BEFF10(char* pThis, void* pOther)
{
    sub_0000000140BF0EA0((Event140BF0EA0*)pOther, (const Bound_140BF0EA0*)(pThis + 8));
}
