// Written by port/gen2.py from the disassembly.

struct Event140D126B0;
struct Bound_140D126B0;
Event140D126B0* sub_0000000140D126B0(Event140D126B0* pEvent, const Bound_140D126B0* pSource);   // 0x0000000140D126B0

// 0x0000000140D125F0
void sub_0000000140D125F0(char* pThis, void* pOther)
{
    sub_0000000140D126B0((Event140D126B0*)pOther, (const Bound_140D126B0*)(pThis + 8));
}
