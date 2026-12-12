// Written by port/gen3.py from the disassembly.

void sub_0000000140750CD0(void* p1, void* p2);   // 0x0000000140750CD0
extern void* g_0000000141EF8568;   // 0x0000000141EF8568
extern void* g_0000000141EF8560;   // 0x0000000141EF8560

// 0x0000000140751CB0
void** sub_0000000140751CB0(void* p1, void** pOut)
{
    sub_0000000140750CD0(p1, pOut);
    pOut[0] = g_0000000141EF8568;
    pOut[1] = g_0000000141EF8560;
    return pOut;
}
