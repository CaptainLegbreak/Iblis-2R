// Written by port/gen2.py from the disassembly.

struct Event1410FBFB0;
struct Source1410FBFB0;
Event1410FBFB0* sub_00000001410FBFB0(Event1410FBFB0* pEvent, const Source1410FBFB0* pSource);   // 0x00000001410FBFB0

// 0x00000001410FBF30
void sub_00000001410FBF30(char* pThis, void* pOther)
{
    sub_00000001410FBFB0((Event1410FBFB0*)pOther, (const Source1410FBFB0*)(pThis + 8));
}
