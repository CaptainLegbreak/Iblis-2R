// Written by port/gen2.py from the disassembly.

struct Event141077D40;
struct Source1410FC1E0;
Event141077D40* sub_0000000141077D40(Event141077D40* pEvent, const Source1410FC1E0* pSource);   // 0x0000000141077D40

// 0x0000000141077280
void sub_0000000141077280(char* pThis, void* pOther)
{
    sub_0000000141077D40((Event141077D40*)pOther, (const Source1410FC1E0*)(pThis + 8));
}
