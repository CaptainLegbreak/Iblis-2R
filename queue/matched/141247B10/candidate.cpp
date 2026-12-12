// Written by port/gen3.py from the disassembly.

void sub_0000000141244FB0(void* p1, void* p2);   // 0x0000000141244FB0
extern void* g_0000000141F674D0;   // 0x0000000141F674D0
extern void* g_0000000141F67500;   // 0x0000000141F67500

// 0x0000000141247B10
void** sub_0000000141247B10(void* p1, void** pOut)
{
    sub_0000000141244FB0(p1, pOut);
    pOut[0] = g_0000000141F674D0;
    pOut[1] = g_0000000141F67500;
    return pOut;
}
