// Written by port/gen3.py from the disassembly.

void sub_0000000141256720(void* p1, void* p2);   // 0x0000000141256720
extern void* g_0000000141F67610;   // 0x0000000141F67610
extern void* g_0000000141F67600;   // 0x0000000141F67600

// 0x0000000141257380
void** sub_0000000141257380(void* p1, void** pOut)
{
    sub_0000000141256720(p1, pOut);
    pOut[0] = g_0000000141F67610;
    pOut[1] = g_0000000141F67600;
    return pOut;
}
