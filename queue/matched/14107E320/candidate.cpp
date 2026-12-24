// Written by port/gen2.py from the disassembly.

struct Event14107E690;
struct Source_14107E690;
Event14107E690* sub_000000014107E690(Event14107E690* pEvent, const Source_14107E690* pSource);   // 0x000000014107E690

// 0x000000014107E320
void sub_000000014107E320(char* pThis, void* pOther)
{
    sub_000000014107E690((Event14107E690*)pOther, (const Source_14107E690*)(pThis + 8));
}
