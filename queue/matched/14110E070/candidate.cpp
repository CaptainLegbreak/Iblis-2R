// Written by port/gen2.py from the disassembly.

struct Event14110F160;
struct Bound_14110F160;
Event14110F160* sub_000000014110F160(Event14110F160* pEvent, const Bound_14110F160* pSource);   // 0x000000014110F160

// 0x000000014110E070
void sub_000000014110E070(char* pThis, void* pOther)
{
    sub_000000014110F160((Event14110F160*)pOther, (const Bound_14110F160*)(pThis + 8));
}
