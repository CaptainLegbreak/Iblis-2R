// Written by port/gen2.py from the disassembly.

struct Event1412DDBA0;
struct Bound_1412DDBA0;
Event1412DDBA0* sub_00000001412DDBA0(Event1412DDBA0* pEvent, const Bound_1412DDBA0* pSource);   // 0x00000001412DDBA0

// 0x00000001412DD800
void sub_00000001412DD800(char* pThis, void* pOther)
{
    sub_00000001412DDBA0((Event1412DDBA0*)pOther, (const Bound_1412DDBA0*)(pThis + 8));
}
