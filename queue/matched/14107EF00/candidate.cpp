// Written by port/gen2.py from the disassembly.

struct Event14107F070;
struct Source_14107F070;
Event14107F070* sub_000000014107F070(Event14107F070* pEvent, const Source_14107F070* pSource);   // 0x000000014107F070

// 0x000000014107EF00
void sub_000000014107EF00(char* pThis, void* pOther)
{
    sub_000000014107F070((Event14107F070*)pOther, (const Source_14107F070*)(pThis + 8));
}
