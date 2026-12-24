// Written by port/gen2.py from the disassembly.

struct Event141099440;
struct Source_141099440;
Event141099440* sub_0000000141099440(Event141099440* pEvent, const Source_141099440* pSource);   // 0x0000000141099440

// 0x00000001410979C0
void sub_00000001410979C0(char* pThis, void* pOther)
{
    sub_0000000141099440((Event141099440*)pOther, (const Source_141099440*)(pThis + 8));
}
