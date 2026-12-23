// Written by port/gen2.py from the disassembly.

struct Event141102AE0;
struct Source_141102AE0;
Event141102AE0* sub_0000000141102AE0(Event141102AE0* pEvent, const Source_141102AE0* pSource);   // 0x0000000141102AE0

// 0x0000000141102680
void sub_0000000141102680(char* pThis, void* pOther)
{
    sub_0000000141102AE0((Event141102AE0*)pOther, (const Source_141102AE0*)(pThis + 8));
}
