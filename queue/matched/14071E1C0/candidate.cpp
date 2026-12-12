// Written by port/gen3.py from the disassembly.

void sub_000000014071D030(void* p1, void* p2);   // 0x000000014071D030
extern void* g_0000000141EF8208;   // 0x0000000141EF8208
extern void* g_0000000141EF8218;   // 0x0000000141EF8218

// 0x000000014071E1C0
void** sub_000000014071E1C0(void* p1, void** pOut)
{
    sub_000000014071D030(p1, pOut);
    pOut[0] = g_0000000141EF8208;
    pOut[1] = g_0000000141EF8218;
    return pOut;
}
