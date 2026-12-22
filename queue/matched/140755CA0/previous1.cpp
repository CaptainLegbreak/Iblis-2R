// Written by port/gen3.py from the disassembly.

void sub_0000000140754EF0(void* p1, void* p2);   // 0x0000000140754EF0
extern void* g_0000000141EF85C8;   // 0x0000000141EF85C8
extern void* g_0000000141EF85C0;   // 0x0000000141EF85C0

// 0x0000000140755CA0
void** sub_0000000140755CA0(void* p1, void** pOut)
{
    sub_0000000140754EF0(p1, pOut);
    pOut[0] = g_0000000141EF85C8;
    pOut[1] = g_0000000141EF85C0;
    return pOut;
}
