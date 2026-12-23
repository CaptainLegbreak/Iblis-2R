// Written by port/gen2.py from the disassembly.

struct Event14110F570;
struct Bound_14110F570;
Event14110F570* sub_000000014110F570(Event14110F570* pEvent, const Bound_14110F570* pSource);   // 0x000000014110F570

// 0x000000014110DB20
void sub_000000014110DB20(char* pThis, void* pOther)
{
    sub_000000014110F570((Event14110F570*)pOther, (const Bound_14110F570*)(pThis + 8));
}
