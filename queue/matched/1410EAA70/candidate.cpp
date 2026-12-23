// Written by port/gen2.py from the disassembly.

struct Event1410EAE30;
struct Source_1410EAE30;
Event1410EAE30* sub_00000001410EAE30(Event1410EAE30* pEvent, const Source_1410EAE30* pSource);   // 0x00000001410EAE30

// 0x00000001410EAA70
void sub_00000001410EAA70(char* pThis, void* pOther)
{
    sub_00000001410EAE30((Event1410EAE30*)pOther, (const Source_1410EAE30*)(pThis + 8));
}
