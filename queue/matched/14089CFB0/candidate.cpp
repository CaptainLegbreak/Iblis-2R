// Written by port/gen2.py from the disassembly.

struct Event14089D180;
struct Bound_14089D180;
Event14089D180* sub_000000014089D180(Event14089D180* pEvent, Bound_14089D180* pSource);   // 0x000000014089D180

// 0x000000014089CFB0
void sub_000000014089CFB0(char* pThis, void* pOther)
{
    sub_000000014089D180((Event14089D180*)pOther, (Bound_14089D180*)(pThis + 8));
}
