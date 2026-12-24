// Written by port/gen3.py from the disassembly.

void sub_0000000140A1B110(void* p1, void* p2);   // 0x0000000140A1B110
extern void* g_0000000141E36A98;   // 0x0000000141E36A98
extern void* g_0000000141E369F8;   // 0x0000000141E369F8

// 0x0000000140A25970
void** sub_0000000140A25970(void* p1, void** pOut)
{
    sub_0000000140A1B110(p1, pOut);
    pOut[0] = g_0000000141E36A98;
    pOut[1] = g_0000000141E369F8;
    return pOut;
}
