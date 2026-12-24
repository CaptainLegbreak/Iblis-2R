// Written by port/gen2.py from the disassembly.

struct Event140BE5390;
struct Bound_140BE5390;
Event140BE5390* sub_0000000140BE5390(Event140BE5390* pEvent, const Bound_140BE5390* pSource);   // 0x0000000140BE5390

// 0x0000000140BE5180
void sub_0000000140BE5180(char* pThis, void* pOther)
{
    sub_0000000140BE5390((Event140BE5390*)pOther, (const Bound_140BE5390*)(pThis + 8));
}
