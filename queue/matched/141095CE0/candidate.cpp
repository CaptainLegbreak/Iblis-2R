// Written by port/gen2.py from the disassembly.

struct Event1410995C0;
struct Source14111DCF0;
Event1410995C0* sub_00000001410995C0(Event1410995C0* pEvent, const Source14111DCF0* pSource);   // 0x00000001410995C0

// 0x0000000141095CE0
void sub_0000000141095CE0(char* pThis, void* pOther)
{
    sub_00000001410995C0((Event1410995C0*)pOther, (const Source14111DCF0*)(pThis + 8));
}
