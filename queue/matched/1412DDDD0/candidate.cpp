// Written by port/gen2.py from the disassembly.

struct Event1412DDBA0;
struct Bound_1412DDBA0;
Event1412DDBA0* sub_00000001412DDF90(Event1412DDBA0* pEvent, const Bound_1412DDBA0* pSource);   // 0x00000001412DDF90

// 0x00000001412DDDD0
void sub_00000001412DDDD0(char* pThis, void* pOther)
{
    sub_00000001412DDF90((Event1412DDBA0*)pOther, (const Bound_1412DDBA0*)(pThis + 8));
}
