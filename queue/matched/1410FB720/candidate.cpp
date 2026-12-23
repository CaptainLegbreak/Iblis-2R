// Written by port/gen2.py from the disassembly.

struct Event1410FC1E0;
struct Source1410FC1E0;
Event1410FC1E0* sub_00000001410FC1E0(Event1410FC1E0* pEvent, const Source1410FC1E0* pSource);   // 0x00000001410FC1E0

// 0x00000001410FB720
void sub_00000001410FB720(char* pThis, void* pOther)
{
    sub_00000001410FC1E0((Event1410FC1E0*)pOther, (const Source1410FC1E0*)(pThis + 8));
}
