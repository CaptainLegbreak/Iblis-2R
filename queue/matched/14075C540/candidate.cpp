// Written by port/gen3.py from the disassembly.

void sub_000000014075B1D0(void* p1, void* p2);   // 0x000000014075B1D0
extern void* g_0000000141EF8660;   // 0x0000000141EF8660
extern void* g_0000000141EF8648;   // 0x0000000141EF8648

// 0x000000014075C540
void** sub_000000014075C540(void* p1, void** pOut)
{
    sub_000000014075B1D0(p1, pOut);
    pOut[0] = g_0000000141EF8660;
    pOut[1] = g_0000000141EF8648;
    return pOut;
}
