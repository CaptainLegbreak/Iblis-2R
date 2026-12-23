// Written by port/gen2.py from the disassembly.

struct Event14110FE30;
struct Bound_14110FE30;
Event14110FE30* sub_000000014110FE30(Event14110FE30* pEvent, const Bound_14110FE30* pSource);   // 0x000000014110FE30

// 0x000000014110CF10
void sub_000000014110CF10(char* pThis, void* pOther)
{
    sub_000000014110FE30((Event14110FE30*)pOther, (const Bound_14110FE30*)(pThis + 8));
}
