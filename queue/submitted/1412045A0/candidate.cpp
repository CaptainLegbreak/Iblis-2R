// Written by port/gen3.py from the disassembly.

void sub_0000000141202990(void* p1, void* p2);   // 0x0000000141202990
extern void* g_0000000141F66F18;   // 0x0000000141F66F18
extern void* g_0000000141F66F28;   // 0x0000000141F66F28

// 0x00000001412045A0
void** sub_00000001412045A0(void* p1, void** pOut)
{
    sub_0000000141202990(p1, pOut);
    pOut[0] = g_0000000141F66F18;
    pOut[1] = g_0000000141F66F28;
    return pOut;
}
