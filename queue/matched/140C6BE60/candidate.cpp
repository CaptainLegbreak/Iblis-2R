// Written by port/gen2.py from the disassembly.

struct Event140C6BFA0;
struct Bound_140C6BFA0;
Event140C6BFA0* sub_0000000140C6BFA0(Event140C6BFA0* pEvent, const Bound_140C6BFA0* pSource);   // 0x0000000140C6BFA0

// 0x0000000140C6BE60
void sub_0000000140C6BE60(char* pThis, void* pOther)
{
    sub_0000000140C6BFA0((Event140C6BFA0*)pOther, (const Bound_140C6BFA0*)(pThis + 8));
}
