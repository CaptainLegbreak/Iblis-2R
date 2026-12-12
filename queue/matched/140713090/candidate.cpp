// Written by port/gen3.py from the disassembly.

void sub_00000001407122B0(void* p1, void* p2);   // 0x00000001407122B0
extern void* g_0000000141EF8190;   // 0x0000000141EF8190
extern void* g_0000000141EF7188;   // 0x0000000141EF7188

// 0x0000000140713090
void** sub_0000000140713090(void* p1, void** pOut)
{
    sub_00000001407122B0(p1, pOut);
    pOut[0] = g_0000000141EF8190;
    pOut[1] = g_0000000141EF7188;
    return pOut;
}
