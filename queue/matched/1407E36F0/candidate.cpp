// Written by port/gen2.py from the disassembly.

struct Event1407E3870;
struct Bound_1407E3870;
Event1407E3870* sub_00000001407E3870(Event1407E3870* pEvent, Bound_1407E3870* pSource);   // 0x00000001407E3870

// 0x00000001407E36F0
void sub_00000001407E36F0(char* pThis, void* pOther)
{
    sub_00000001407E3870((Event1407E3870*)pOther, (Bound_1407E3870*)(pThis + 8));
}
