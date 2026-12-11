// Written by port/gen3.py from the disassembly.

void sub_0000000141256720(void* p1, void* p2);   // 0x0000000141256720
extern void* g_0000000141F67608;   // 0x0000000141F67608
extern void* g_0000000141F67620;   // 0x0000000141F67620

// 0x00000001412575D0
void** sub_00000001412575D0(void* p1, void** pOut)
{
    sub_0000000141256720(p1, pOut);
    pOut[0] = g_0000000141F67608;
    pOut[1] = g_0000000141F67620;
    return pOut;
}
