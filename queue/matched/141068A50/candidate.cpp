// Written by port/gen2.py from the disassembly.

struct Event_141068E50;
struct Source_141068E50;
Event_141068E50* sub_0000000141068E50(Event_141068E50* pEvent, const Source_141068E50* pSource);   // 0x0000000141068E50

// 0x0000000141068A50
void sub_0000000141068A50(char* pThis, void* pOther)
{
    sub_0000000141068E50((Event_141068E50*)pOther, (const Source_141068E50*)(pThis + 8));
}
