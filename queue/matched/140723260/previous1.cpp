// Written by port/gen3.py from the disassembly.

void sub_0000000140722210(void* p1, void* p2);   // 0x0000000140722210
extern void* g_0000000141EF8290;   // 0x0000000141EF8290
extern void* g_0000000141EF8288;   // 0x0000000141EF8288

// 0x0000000140723260
void** sub_0000000140723260(void* p1, void** pOut)
{
    sub_0000000140722210(p1, pOut);
    pOut[0] = g_0000000141EF8290;
    pOut[1] = g_0000000141EF8288;
    return pOut;
}
