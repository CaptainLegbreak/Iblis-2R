// Written by port/gen2.py from the disassembly.

struct Event14111DCF0;
struct Source14111DCF0;
Event14111DCF0* sub_000000014111DCF0(Event14111DCF0* pEvent, const Source14111DCF0* pSource);   // 0x000000014111DCF0

// 0x000000014111A330
void sub_000000014111A330(char* pThis, void* pOther)
{
    sub_000000014111DCF0((Event14111DCF0*)pOther, (const Source14111DCF0*)(pThis + 8));
}
