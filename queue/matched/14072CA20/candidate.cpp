// Written by port/gen3.py from the disassembly.

void sub_000000014072B8B0(void* p1, void* p2);   // 0x000000014072B8B0
extern void* g_0000000141EF8310;   // 0x0000000141EF8310
extern void* g_0000000141EF8300;   // 0x0000000141EF8300

// 0x000000014072CA20
void** sub_000000014072CA20(void* p1, void** pOut)
{
    sub_000000014072B8B0(p1, pOut);
    pOut[0] = g_0000000141EF8310;
    pOut[1] = g_0000000141EF8300;
    return pOut;
}
