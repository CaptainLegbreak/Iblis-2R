// Written by port/gen3.py from the disassembly.

void sub_000000014074F950(void* p1, void* p2);   // 0x000000014074F950
extern void* g_0000000141EF8548;   // 0x0000000141EF8548
extern void* g_0000000141EF8550;   // 0x0000000141EF8550

// 0x0000000140750A40
void** sub_0000000140750A40(void* p1, void** pOut)
{
    sub_000000014074F950(p1, pOut);
    pOut[0] = g_0000000141EF8548;
    pOut[1] = g_0000000141EF8550;
    return pOut;
}
