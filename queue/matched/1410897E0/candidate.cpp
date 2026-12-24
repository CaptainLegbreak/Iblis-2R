// Written by port/gen2.py from the disassembly.

struct Event14108B0E0;
struct Bound_14108B0E0;
Event14108B0E0* sub_000000014108B0E0(Event14108B0E0* pEvent, const Bound_14108B0E0* pSource);   // 0x000000014108B0E0

// 0x00000001410897E0
void sub_00000001410897E0(char* pThis, void* pOther)
{
    sub_000000014108B0E0((Event14108B0E0*)pOther, (const Bound_14108B0E0*)(pThis + 8));
}
