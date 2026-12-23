// Written by port/gen2.py from the disassembly.

struct Event14110F440;
struct Bound_14110F440;
Event14110F440* sub_000000014110F440(Event14110F440* pEvent, const Bound_14110F440* pSource);   // 0x000000014110F440

// 0x000000014110DC80
void sub_000000014110DC80(char* pThis, void* pOther)
{
    sub_000000014110F440((Event14110F440*)pOther, (const Bound_14110F440*)(pThis + 8));
}
