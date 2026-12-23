// Written by port/gen2.py from the disassembly.

struct Event141103430;
struct Source_141103430;
Event141103430* sub_0000000141103430(Event141103430* pEvent, const Source_141103430* pSource);   // 0x0000000141103430

// 0x00000001411032C0
void sub_00000001411032C0(char* pThis, void* pOther)
{
    sub_0000000141103430((Event141103430*)pOther, (const Source_141103430*)(pThis + 8));
}
