// Written by port/gen3.py from the disassembly.

void sub_0000000141297970(void* p1, void* p2);   // 0x0000000141297970
extern void* g_0000000141F67BD0;   // 0x0000000141F67BD0
extern void* g_0000000141F67C30;   // 0x0000000141F67C30

// 0x0000000141298B60
void** sub_0000000141298B60(void* p1, void** pOut)
{
    sub_0000000141297970(p1, pOut);
    pOut[0] = g_0000000141F67BD0;
    pOut[1] = g_0000000141F67C30;
    return pOut;
}
