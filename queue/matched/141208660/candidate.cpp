// Written by port/gen3.py from the disassembly.

void sub_0000000141206020(void* p1, void* p2);   // 0x0000000141206020
extern void* g_0000000141F66F50;   // 0x0000000141F66F50
extern void* g_0000000141F66F58;   // 0x0000000141F66F58

// 0x0000000141208660
void** sub_0000000141208660(void* p1, void** pOut)
{
    sub_0000000141206020(p1, pOut);
    pOut[0] = g_0000000141F66F50;
    pOut[1] = g_0000000141F66F58;
    return pOut;
}
