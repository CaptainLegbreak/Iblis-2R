// Written by port/gen2.py from the disassembly.

struct Event140C607A0;
struct Bound_140C607A0;
Event140C607A0* sub_0000000140C607A0(Event140C607A0* pEvent, const Bound_140C607A0* pSource);   // 0x0000000140C607A0

// 0x0000000140C60590
void sub_0000000140C60590(char* pThis, void* pOther)
{
    sub_0000000140C607A0((Event140C607A0*)pOther, (const Bound_140C607A0*)(pThis + 8));
}
