// Written by port/gen2.py from the disassembly.

struct Event140C8FC50;
struct Bound_140C8FC50;
Event140C8FC50* sub_0000000140C8FC50(Event140C8FC50* pEvent, const Bound_140C8FC50* pSource);   // 0x0000000140C8FC50

// 0x0000000140C8FB90
void sub_0000000140C8FB90(char* pThis, void* pOther)
{
    sub_0000000140C8FC50((Event140C8FC50*)pOther, (const Bound_140C8FC50*)(pThis + 8));
}
