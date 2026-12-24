// Written by port/gen2.py from the disassembly.

struct Event1410992C0;
struct Bound_1410992C0;
Event1410992C0* sub_00000001410992C0(Event1410992C0* pEvent, const Bound_1410992C0* pSource);   // 0x00000001410992C0

// 0x0000000141097E30
void sub_0000000141097E30(char* pThis, void* pOther)
{
    sub_00000001410992C0((Event1410992C0*)pOther, (const Bound_1410992C0*)(pThis + 8));
}
