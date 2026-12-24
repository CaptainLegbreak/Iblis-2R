// Written by port/gen2.py from the disassembly.

struct Event140CC6400;
struct Source140D4A180;
Event140CC6400* sub_0000000140CC6400(Event140CC6400* pEvent, const Source140D4A180* pSource);   // 0x0000000140CC6400

// 0x0000000140CC61E0
void sub_0000000140CC61E0(char* pThis, void* pOther)
{
    sub_0000000140CC6400((Event140CC6400*)pOther, (const Source140D4A180*)(pThis + 8));
}
