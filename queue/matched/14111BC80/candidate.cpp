// Written by port/gen2.py from the disassembly.

struct Event14111DC00;
struct Bound_14111DC00;
Event14111DC00* sub_000000014111DC00(Event14111DC00* pEvent, const Bound_14111DC00* pSource);   // 0x000000014111DC00

// 0x000000014111BC80
void sub_000000014111BC80(char* pThis, void* pOther)
{
    sub_000000014111DC00((Event14111DC00*)pOther, (const Bound_14111DC00*)(pThis + 8));
}
