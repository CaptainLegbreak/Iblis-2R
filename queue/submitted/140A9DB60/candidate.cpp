// Written by port/gen3.py from the disassembly.

void sub_0000000140A94E40(void* p1, void* p2);   // 0x0000000140A94E40
extern void* g_0000000141F25CE0;   // 0x0000000141F25CE0
extern void* g_0000000141F25C28;   // 0x0000000141F25C28

// 0x0000000140A9DB60
void** sub_0000000140A9DB60(void* p1, void** pOut)
{
    sub_0000000140A94E40(p1, pOut);
    pOut[0] = g_0000000141F25CE0;
    pOut[1] = g_0000000141F25C28;
    return pOut;
}
