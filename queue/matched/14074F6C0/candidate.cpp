// Written by port/gen3.py from the disassembly.

void sub_000000014074D110(void* p1, void* p2);   // 0x000000014074D110
extern void* g_0000000141EF8540;   // 0x0000000141EF8540
extern void* g_0000000141EF8530;   // 0x0000000141EF8530

// 0x000000014074F6C0
void** sub_000000014074F6C0(void* p1, void** pOut)
{
    sub_000000014074D110(p1, pOut);
    pOut[0] = g_0000000141EF8540;
    pOut[1] = g_0000000141EF8530;
    return pOut;
}
