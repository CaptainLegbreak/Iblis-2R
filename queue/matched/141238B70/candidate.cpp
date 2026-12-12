// Written by port/gen3.py from the disassembly.

void sub_0000000141236600(void* p1, void* p2);   // 0x0000000141236600
extern void* g_0000000141F67330;   // 0x0000000141F67330
extern void* g_0000000141F67348;   // 0x0000000141F67348

// 0x0000000141238B70
void** sub_0000000141238B70(void* p1, void** pOut)
{
    sub_0000000141236600(p1, pOut);
    pOut[0] = g_0000000141F67330;
    pOut[1] = g_0000000141F67348;
    return pOut;
}
