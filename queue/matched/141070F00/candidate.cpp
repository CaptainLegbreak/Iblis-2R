// Written by port/gen2.py from the disassembly.

struct Event_1410710C0;
struct Source_1410710C0;
Event_1410710C0* sub_00000001410710C0(Event_1410710C0* pEvent, const Source_1410710C0* pSource);   // 0x00000001410710C0

// 0x0000000141070F00
void sub_0000000141070F00(char* pThis, void* pOther)
{
    sub_00000001410710C0((Event_1410710C0*)pOther, (const Source_1410710C0*)(pThis + 8));
}
