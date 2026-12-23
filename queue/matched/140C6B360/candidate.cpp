// Written by port/gen2.py from the disassembly.

struct Event140C6C2F0;
struct Bound_140C6C2F0;
Event140C6C2F0* sub_0000000140C6C2F0(Event140C6C2F0* pEvent, const Bound_140C6C2F0* pSource);   // 0x0000000140C6C2F0

// 0x0000000140C6B360
void sub_0000000140C6B360(char* pThis, void* pOther)
{
    sub_0000000140C6C2F0((Event140C6C2F0*)pOther, (const Bound_140C6C2F0*)(pThis + 8));
}
