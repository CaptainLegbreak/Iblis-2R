// Written by port/gen3.py from the disassembly.

void sub_0000000141297970(void* p1, void* p2);   // 0x0000000141297970
extern void* g_0000000141F67C10;   // 0x0000000141F67C10
extern void* g_0000000141F67BE8;   // 0x0000000141F67BE8

// 0x000000014129A570
void** sub_000000014129A570(void* p1, void** pOut)
{
    sub_0000000141297970(p1, pOut);
    pOut[0] = g_0000000141F67C10;
    pOut[1] = g_0000000141F67BE8;
    return pOut;
}
