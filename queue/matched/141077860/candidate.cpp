// Written by port/gen2.py from the disassembly.

struct Event141077B80;
struct Source1410FC020;
Event141077B80* sub_0000000141077B80(Event141077B80* pEvent, const Source1410FC020* pSource);   // 0x0000000141077B80

// 0x0000000141077860
void sub_0000000141077860(char* pThis, void* pOther)
{
    sub_0000000141077B80((Event141077B80*)pOther, (const Source1410FC020*)(pThis + 8));
}
