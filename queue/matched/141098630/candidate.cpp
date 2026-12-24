// Written by port/gen2.py from the disassembly.

struct Event1410990C0;
struct Bound_1410990C0;
Event1410990C0* sub_00000001410990C0(Event1410990C0* pEvent, const Bound_1410990C0* pSource);   // 0x00000001410990C0

// 0x0000000141098630
void sub_0000000141098630(char* pThis, void* pOther)
{
    sub_00000001410990C0((Event1410990C0*)pOther, (const Bound_1410990C0*)(pThis + 8));
}
