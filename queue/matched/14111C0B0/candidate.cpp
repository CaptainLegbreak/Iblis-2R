// Written by port/gen2.py from the disassembly.

struct Event14111DB70;
struct Source_14111DB70;
Event14111DB70* sub_000000014111DB70(Event14111DB70* pEvent, const Source_14111DB70* pSource);   // 0x000000014111DB70

// 0x000000014111C0B0
void sub_000000014111C0B0(char* pThis, void* pOther)
{
    sub_000000014111DB70((Event14111DB70*)pOther, (const Source_14111DB70*)(pThis + 8));
}
