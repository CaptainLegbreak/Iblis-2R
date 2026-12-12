// Written by port/gen3.py from the disassembly.

void sub_00000001411C3060(void* p1, void* p2);   // 0x00000001411C3060
extern void* g_0000000141F66910;   // 0x0000000141F66910
extern void* g_0000000141F66950;   // 0x0000000141F66950

// 0x00000001411C41E0
void** sub_00000001411C41E0(void* p1, void** pOut)
{
    sub_00000001411C3060(p1, pOut);
    pOut[0] = g_0000000141F66910;
    pOut[1] = g_0000000141F66950;
    return pOut;
}
