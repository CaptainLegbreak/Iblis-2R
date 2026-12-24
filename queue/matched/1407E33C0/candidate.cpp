// Written by port/gen2.py from the disassembly.

struct Event1407E3920;
struct Bound_1407E3920;
Event1407E3920* sub_00000001407E3920(Event1407E3920* pEvent, Bound_1407E3920* pSource);   // 0x00000001407E3920

// 0x00000001407E33C0
void sub_00000001407E33C0(char* pThis, void* pOther)
{
    sub_00000001407E3920((Event1407E3920*)pOther, (Bound_1407E3920*)(pThis + 8));
}
