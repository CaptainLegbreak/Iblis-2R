// Written by port/gen3.py from the disassembly.

void sub_0000000140742870(void* p1, void* p2);   // 0x0000000140742870
extern void* g_0000000141EF8488;   // 0x0000000141EF8488
extern void* g_0000000141EF8480;   // 0x0000000141EF8480

// 0x0000000140743740
void** sub_0000000140743740(void* p1, void** pOut)
{
    sub_0000000140742870(p1, pOut);
    pOut[0] = g_0000000141EF8488;
    pOut[1] = g_0000000141EF8480;
    return pOut;
}
