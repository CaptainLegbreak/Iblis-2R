// Written by port/gen2.py from the disassembly.

struct Event140854AD0;
struct Bound_140854AD0;
Event140854AD0* sub_0000000140854AD0(Event140854AD0* pEvent, Bound_140854AD0* pSource);   // 0x0000000140854AD0

// 0x0000000140854570
void sub_0000000140854570(char* pThis, void* pOther)
{
    sub_0000000140854AD0((Event140854AD0*)pOther, (Bound_140854AD0*)(pThis + 8));
}
