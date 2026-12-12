// Written by port/gen3.py from the disassembly.

void sub_0000000141258000(void* p1, void* p2);   // 0x0000000141258000
extern void* g_0000000141F67648;   // 0x0000000141F67648
extern void* g_0000000141F67698;   // 0x0000000141F67698

// 0x0000000141259B30
void** sub_0000000141259B30(void* p1, void** pOut)
{
    sub_0000000141258000(p1, pOut);
    pOut[0] = g_0000000141F67648;
    pOut[1] = g_0000000141F67698;
    return pOut;
}
