// Written by port/gen2.py from the disassembly.

struct Event1410FC020;
struct Source1410FC020;
Event1410FC020* sub_00000001410FC020(Event1410FC020* pEvent, const Source1410FC020* pSource);   // 0x00000001410FC020

// 0x00000001410FBD00
void sub_00000001410FBD00(char* pThis, void* pOther)
{
    sub_00000001410FC020((Event1410FC020*)pOther, (const Source1410FC020*)(pThis + 8));
}
