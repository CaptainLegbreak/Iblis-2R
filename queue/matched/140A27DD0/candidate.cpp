// Written by port/gen3.py from the disassembly.

void sub_0000000140A1B110(void* p1, void* p2);   // 0x0000000140A1B110
extern void* g_0000000141E36960;   // 0x0000000141E36960
extern void* g_0000000141E36A60;   // 0x0000000141E36A60

// 0x0000000140A27DD0
void** sub_0000000140A27DD0(void* p1, void** pOut)
{
    sub_0000000140A1B110(p1, pOut);
    pOut[0] = g_0000000141E36960;
    pOut[1] = g_0000000141E36A60;
    return pOut;
}
