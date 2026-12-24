// Written by port/gen2.py from the disassembly.

struct Event14107E720;
struct Source_14107E720;
Event14107E720* sub_000000014107E720(Event14107E720* pEvent, const Source_14107E720* pSource);   // 0x000000014107E720

// 0x000000014107E2C0
void sub_000000014107E2C0(char* pThis, void* pOther)
{
    sub_000000014107E720((Event14107E720*)pOther, (const Source_14107E720*)(pThis + 8));
}
