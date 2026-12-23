// Written by port/gen2.py from the disassembly.

struct Event140D4A180;
struct Source140D4A180;
Event140D4A180* sub_0000000140D4A180(Event140D4A180* pEvent, const Source140D4A180* pSource);   // 0x0000000140D4A180

// 0x0000000140D49F60
void sub_0000000140D49F60(char* pThis, void* pOther)
{
    sub_0000000140D4A180((Event140D4A180*)pOther, (const Source140D4A180*)(pThis + 8));
}
