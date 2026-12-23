// Written by port/gen2.py from the disassembly.

struct Event141102A50;
struct Source_141102A50;
Event141102A50* sub_0000000141102A50(Event141102A50* pEvent, const Source_141102A50* pSource);   // 0x0000000141102A50

// 0x00000001411026E0
void sub_00000001411026E0(char* pThis, void* pOther)
{
    sub_0000000141102A50((Event141102A50*)pOther, (const Source_141102A50*)(pThis + 8));
}
