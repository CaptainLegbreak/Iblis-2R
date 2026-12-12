// Written by port/gen3.py from the disassembly.

void sub_0000000140721190(void* p1, void* p2);   // 0x0000000140721190
extern void* g_0000000141EF8268;   // 0x0000000141EF8268
extern void* g_0000000141EF8258;   // 0x0000000141EF8258

// 0x0000000140721C30
void** sub_0000000140721C30(void* p1, void** pOut)
{
    sub_0000000140721190(p1, pOut);
    pOut[0] = g_0000000141EF8268;
    pOut[1] = g_0000000141EF8258;
    return pOut;
}
