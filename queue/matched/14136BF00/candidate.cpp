// Written by port/gen2.py from the disassembly.

struct Event14136C450;
struct Bound_14136C450;
Event14136C450* sub_000000014136C450(Event14136C450* pEvent, const Bound_14136C450* pSource);   // 0x000000014136C450

// 0x000000014136BF00
void sub_000000014136BF00(char* pThis, void* pOther)
{
    sub_000000014136C450((Event14136C450*)pOther, (const Bound_14136C450*)(pThis + 8));
}
