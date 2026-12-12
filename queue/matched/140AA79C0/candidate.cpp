// Written by port/gen3.py from the disassembly.

void sub_0000000140A94E40(void* p1, void* p2);   // 0x0000000140A94E40
extern void* g_0000000141F25CF8;   // 0x0000000141F25CF8
extern void* g_0000000141F25CF0;   // 0x0000000141F25CF0

// 0x0000000140AA79C0
void** sub_0000000140AA79C0(void* p1, void** pOut)
{
    sub_0000000140A94E40(p1, pOut);
    pOut[0] = g_0000000141F25CF8;
    pOut[1] = g_0000000141F25CF0;
    return pOut;
}
