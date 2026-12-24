// Written by port/gen2.py from the disassembly.

struct Event14131D950;
struct Bound_14131D950;
Event14131D950* sub_000000014131D950(Event14131D950* pEvent, const Bound_14131D950* pSource);   // 0x000000014131D950

// 0x000000014131D870
void sub_000000014131D870(char* pThis, void* pOther)
{
    sub_000000014131D950((Event14131D950*)pOther, (const Bound_14131D950*)(pThis + 8));
}
