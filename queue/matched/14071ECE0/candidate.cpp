// Written by port/gen3.py from the disassembly.

void sub_000000014071D030(void* p1, void* p2);   // 0x000000014071D030
extern void* g_0000000141EF8210;   // 0x0000000141EF8210
extern void* g_0000000141EF8220;   // 0x0000000141EF8220

// 0x000000014071ECE0
void** sub_000000014071ECE0(void* p1, void** pOut)
{
    sub_000000014071D030(p1, pOut);
    pOut[0] = g_0000000141EF8210;
    pOut[1] = g_0000000141EF8220;
    return pOut;
}
