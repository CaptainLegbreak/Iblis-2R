// Written by port/gen2.py from the disassembly.

struct Event140BE5320;
struct Source140C60730;
Event140BE5320* sub_0000000140BE5320(Event140BE5320* pEvent, const Source140C60730* pSource);   // 0x0000000140BE5320

// 0x0000000140BE5210
void sub_0000000140BE5210(char* pThis, void* pOther)
{
    sub_0000000140BE5320((Event140BE5320*)pOther, (const Source140C60730*)(pThis + 8));
}
