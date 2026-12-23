// Written by port/gen2.py from the disassembly.

struct Event_141372B90;
struct Source_141372B90;
Event_141372B90* sub_0000000141372B90(Event_141372B90* pEvent, const Source_141372B90* pSource);   // 0x0000000141372B90

// 0x0000000141372900
void sub_0000000141372900(char* pThis, void* pOther)
{
    sub_0000000141372B90((Event_141372B90*)pOther, (const Source_141372B90*)(pThis + 8));
}
