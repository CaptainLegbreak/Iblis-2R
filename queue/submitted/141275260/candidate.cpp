// Written by port/gen3.py from the disassembly.

void sub_0000000141272A10(void* p1, void* p2);   // 0x0000000141272A10
extern void* g_0000000141F678E0;   // 0x0000000141F678E0
extern void* g_0000000141F67920;   // 0x0000000141F67920

// 0x0000000141275260
void** sub_0000000141275260(void* p1, void** pOut)
{
    sub_0000000141272A10(p1, pOut);
    pOut[0] = g_0000000141F678E0;
    pOut[1] = g_0000000141F67920;
    return pOut;
}
