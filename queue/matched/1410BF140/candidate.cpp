// Written by port/gen2.py from the disassembly.

struct Event1410BF240;
struct Source_1410BF240;
Event1410BF240* sub_00000001410BF240(Event1410BF240* pEvent, Source_1410BF240* pSource);   // 0x00000001410BF240

// 0x00000001410BF140
void sub_00000001410BF140(char* pThis, void* pOther)
{
    sub_00000001410BF240((Event1410BF240*)pOther, (Source_1410BF240*)(pThis + 8));
}
