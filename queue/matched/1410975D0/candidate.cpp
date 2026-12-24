// Written by port/gen2.py from the disassembly.

struct Event1410994D0;
struct Bound_1410994D0;
Event1410994D0* sub_00000001410994D0(Event1410994D0* pEvent, const Bound_1410994D0* pSource);   // 0x00000001410994D0

// 0x00000001410975D0
void sub_00000001410975D0(char* pThis, void* pOther)
{
    sub_00000001410994D0((Event1410994D0*)pOther, (const Bound_1410994D0*)(pThis + 8));
}
