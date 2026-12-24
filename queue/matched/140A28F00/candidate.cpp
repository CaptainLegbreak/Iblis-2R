// Written by port/gen3.py from the disassembly.

void sub_0000000140A1B110(void* p1, void* p2);   // 0x0000000140A1B110
extern void* g_0000000141E36980;   // 0x0000000141E36980
extern void* g_0000000141E36A28;   // 0x0000000141E36A28

// 0x0000000140A28F00
void** sub_0000000140A28F00(void* p1, void** pOut)
{
    sub_0000000140A1B110(p1, pOut);
    pOut[0] = g_0000000141E36980;
    pOut[1] = g_0000000141E36A28;
    return pOut;
}
