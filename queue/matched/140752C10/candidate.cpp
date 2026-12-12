// Written by port/gen3.py from the disassembly.

void sub_0000000140751F40(void* p1, void* p2);   // 0x0000000140751F40
extern void* g_0000000141EF8580;   // 0x0000000141EF8580
extern void* g_0000000141EF8578;   // 0x0000000141EF8578

// 0x0000000140752C10
void** sub_0000000140752C10(void* p1, void** pOut)
{
    sub_0000000140751F40(p1, pOut);
    pOut[0] = g_0000000141EF8580;
    pOut[1] = g_0000000141EF8578;
    return pOut;
}
