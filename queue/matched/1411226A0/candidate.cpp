// Written by port/gen2.py from the disassembly.

struct Event141122C60;
struct Source_141122C60;
Event141122C60* sub_0000000141122C60(Event141122C60* pEvent, const Source_141122C60* pSource);   // 0x0000000141122C60

// 0x00000001411226A0
void sub_00000001411226A0(char* pThis, void* pOther)
{
    sub_0000000141122C60((Event141122C60*)pOther, (const Source_141122C60*)(pThis + 8));
}
