// Written by port/gen2.py from the disassembly.

struct Event141077C60;
struct Source1410FC100;
Event141077C60* sub_0000000141077C60(Event141077C60* pEvent, const Source1410FC100* pSource);   // 0x0000000141077C60

// 0x0000000141077560
void sub_0000000141077560(char* pThis, void* pOther)
{
    sub_0000000141077C60((Event141077C60*)pOther, (const Source1410FC100*)(pThis + 8));
}
