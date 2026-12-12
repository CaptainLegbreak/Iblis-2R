// Written by port/gen3.py from the disassembly.

void sub_0000000141228F10(void* p1, void* p2);   // 0x0000000141228F10
extern void* g_0000000141F67288;   // 0x0000000141F67288
extern void* g_0000000141F672A8;   // 0x0000000141F672A8

// 0x000000014122A7F0
void** sub_000000014122A7F0(void* p1, void** pOut)
{
    sub_0000000141228F10(p1, pOut);
    pOut[0] = g_0000000141F67288;
    pOut[1] = g_0000000141F672A8;
    return pOut;
}
