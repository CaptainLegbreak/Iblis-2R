// Written by port/gen2.py from the disassembly.

struct Event141122B70;
struct Source_141122B70;
Event141122B70* sub_0000000141122B70(Event141122B70* pEvent, const Source_141122B70* pSource);   // 0x0000000141122B70

// 0x0000000141122770
void sub_0000000141122770(char* pThis, void* pOther)
{
    sub_0000000141122B70((Event141122B70*)pOther, (const Source_141122B70*)(pThis + 8));
}
