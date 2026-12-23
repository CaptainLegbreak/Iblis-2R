// Written by port/gen2.py from the disassembly.

struct Event14136C3E0;
struct Bound_14136C3E0;
Event14136C3E0* sub_000000014136C3E0(Event14136C3E0* pEvent, const Bound_14136C3E0* pSource);   // 0x000000014136C3E0

// 0x000000014136C060
void sub_000000014136C060(char* pThis, void* pOther)
{
    sub_000000014136C3E0((Event14136C3E0*)pOther, (const Bound_14136C3E0*)(pThis + 8));
}
