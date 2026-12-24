// Written by port/gen2.py from the disassembly.

struct Event_1412E3EC0;
struct Source_1412E3EC0;
Event_1412E3EC0* sub_00000001412E3EC0(Event_1412E3EC0* pEvent, const Source_1412E3EC0* pSource);   // 0x00000001412E3EC0

// 0x00000001412E3C10
void sub_00000001412E3C10(char* pThis, void* pOther)
{
    sub_00000001412E3EC0((Event_1412E3EC0*)pOther, (const Source_1412E3EC0*)(pThis + 8));
}
