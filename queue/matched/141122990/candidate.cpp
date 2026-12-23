// Written by port/gen2.py from the disassembly.

struct Event141122A60;
struct Source_141122A60;
Event141122A60* sub_0000000141122A60(Event141122A60* pEvent, const Source_141122A60* pSource);   // 0x0000000141122A60

// 0x0000000141122990
void sub_0000000141122990(char* pThis, void* pOther)
{
    sub_0000000141122A60((Event141122A60*)pOther, (const Source_141122A60*)(pThis + 8));
}
