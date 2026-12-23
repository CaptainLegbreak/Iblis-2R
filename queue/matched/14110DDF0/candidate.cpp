// Written by port/gen2.py from the disassembly.

struct Event14110F320;
struct Bound_14110F320;
Event14110F320* sub_000000014110F320(Event14110F320* pEvent, const Bound_14110F320* pSource);   // 0x000000014110F320

// 0x000000014110DDF0
void sub_000000014110DDF0(char* pThis, void* pOther)
{
    sub_000000014110F320((Event14110F320*)pOther, (const Bound_14110F320*)(pThis + 8));
}
