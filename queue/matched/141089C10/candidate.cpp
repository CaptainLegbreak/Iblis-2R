// Written by port/gen2.py from the disassembly.

struct Event14108ADF0;
struct Bound_14108ADF0;
Event14108ADF0* sub_000000014108ADF0(Event14108ADF0* pEvent, const Bound_14108ADF0* pSource);   // 0x000000014108ADF0

// 0x0000000141089C10
void sub_0000000141089C10(char* pThis, void* pOther)
{
    sub_000000014108ADF0((Event14108ADF0*)pOther, (const Bound_14108ADF0*)(pThis + 8));
}
