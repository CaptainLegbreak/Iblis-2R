// Written by port/gen3.py from the disassembly.

void sub_0000000141262CB0(void* p1, void* p2);   // 0x0000000141262CB0
extern void* g_0000000141F67798;   // 0x0000000141F67798
extern void* g_0000000141F67750;   // 0x0000000141F67750

// 0x0000000141265E80
void** sub_0000000141265E80(void* p1, void** pOut)
{
    sub_0000000141262CB0(p1, pOut);
    pOut[0] = g_0000000141F67798;
    pOut[1] = g_0000000141F67750;
    return pOut;
}
