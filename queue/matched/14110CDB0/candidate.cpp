// Written by port/gen2.py from the disassembly.

struct Event14110FF50;
struct Bound_14110FF50;
Event14110FF50* sub_000000014110FF50(Event14110FF50* pEvent, const Bound_14110FF50* pSource);   // 0x000000014110FF50

// 0x000000014110CDB0
void sub_000000014110CDB0(char* pThis, void* pOther)
{
    sub_000000014110FF50((Event14110FF50*)pOther, (const Bound_14110FF50*)(pThis + 8));
}
