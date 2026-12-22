// Written by port/gen3.py from the disassembly.

void sub_00000001412BD420(void* p1, void* p2);   // 0x00000001412BD420
extern void* g_0000000141F67EA8;   // 0x0000000141F67EA8
extern void* g_0000000141F67EB0;   // 0x0000000141F67EB0

// 0x00000001412BEF60
void** sub_00000001412BEF60(void* p1, void** pOut)
{
    sub_00000001412BD420(p1, pOut);
    pOut[0] = g_0000000141F67EA8;
    pOut[1] = g_0000000141F67EB0;
    return pOut;
}
